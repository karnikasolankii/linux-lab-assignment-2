#!/usr/bin/env bash

set -u

SOURCE_DIR="${1:-submissions}"
BACKUP_DIR="${2:-backup_unique}"
REPORT_FILE="${3:-report.txt}"
ERROR_FILE="${4:-errors.log}"
DUPLICATE_FILE="${5:-duplicates.txt}"

# Previous output files clear karo.
: > "$ERROR_FILE"
: > "$DUPLICATE_FILE"

# Temporary file mein unique checksums store honge.
HASH_FILE=$(mktemp)

# Script exit hote hi temporary file delete ho jayegi.
trap 'rm -f "$HASH_FILE"' EXIT

# Source directory check.
if [[ ! -d "$SOURCE_DIR" ]]; then
    echo "Error: source directory '$SOURCE_DIR' does not exist." |
        tee -a "$ERROR_FILE" >&2
    exit 1
fi

# Backup directory create karo.
if ! mkdir -p "$BACKUP_DIR" 2>>"$ERROR_FILE"; then
    echo "Error: could not create backup directory '$BACKUP_DIR'." |
        tee -a "$ERROR_FILE" >&2
    exit 1
fi

processed=0
duplicates=0
backed_up=0

# Linux aur macOS dono ke liye checksum function.
calculate_hash() {
    if command -v sha256sum >/dev/null 2>&1; then
        sha256sum "$1" | awk '{print $1}'
    elif command -v shasum >/dev/null 2>&1; then
        shasum -a 256 "$1" | awk '{print $1}'
    else
        echo "Error: no SHA-256 checksum command found." >> "$ERROR_FILE"
        return 1
    fi
}

while IFS= read -r file; do
    processed=$((processed + 1))

    if ! hash=$(calculate_hash "$file" 2>>"$ERROR_FILE"); then
        echo "Could not calculate checksum for: $file" >> "$ERROR_FILE"
        continue
    fi

    # Check whether hash was already stored.
    existing_file=$(awk -F '|' -v target="$hash" '
        $1 == target {
            print substr($0, index($0, "|") + 1)
            exit
        }
    ' "$HASH_FILE")

    if [[ -n "$existing_file" ]]; then
        duplicates=$((duplicates + 1))

        printf '%s is a duplicate of %s\n' \
            "$file" \
            "$existing_file" \
            >> "$DUPLICATE_FILE"

        continue
    fi

    # First occurrence of this checksum.
    printf '%s|%s\n' "$hash" "$file" >> "$HASH_FILE"

    relative_path="${file#"$SOURCE_DIR"/}"
    destination="$BACKUP_DIR/$relative_path"

    if mkdir -p "$(dirname "$destination")" 2>>"$ERROR_FILE" &&
       cp -p "$file" "$destination" 2>>"$ERROR_FILE"; then

        backed_up=$((backed_up + 1))
    else
        echo "Could not back up: $file" >> "$ERROR_FILE"
    fi

done < <(find "$SOURCE_DIR" -type f 2>>"$ERROR_FILE")

{
    echo "Submission Processing Report"
    echo "============================"
    echo "Source directory         : $SOURCE_DIR"
    echo "Backup directory         : $BACKUP_DIR"
    echo "Files processed          : $processed"
    echo "Duplicate files          : $duplicates"
    echo "Unique files backed up   : $backed_up"
    echo "Duplicate details        : $DUPLICATE_FILE"
    echo "Error log                : $ERROR_FILE"
} > "$REPORT_FILE"

cat "$REPORT_FILE"