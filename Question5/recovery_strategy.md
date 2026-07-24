# Vim/vi Crash Recovery Mechanisms

## 1. Swap Files

While editing a file, Vim normally creates a temporary swap file. For a file
named `config.conf`, the swap file may look like:

```text
.config.conf.swp
```

The swap file stores recovery information, including recent unsaved changes.

After a crash, recovery can be attempted using:

```bash
vim -r config.conf
```

Vim may also automatically detect the swap file when the original file is
opened again.

Swap files are one of the most useful recovery mechanisms because they can
restore changes that were not yet written to the original file.

---

## 2. Undo History

Undo history stores previous editing states.

Inside Vim:

```vim
u
```

undoes the most recent change.

```vim
Ctrl-r
```

redoes an undone change.

Persistent undo can be enabled using:

```vim
set undofile
```

Persistent undo allows undo history to remain available even after Vim is
closed and reopened.

Undo history is useful, but it should not be the only recovery method because
persistent undo may not have been enabled before the crash.

---

## 3. Registers

Vim registers store text that was copied, deleted, or changed.

Registers can be viewed using:

```vim
:registers
```

A particular register can be inserted using a command such as:

```vim
"0p
```

Registers may help recover a deleted text fragment. However, they are not a
complete file-recovery mechanism because they store only selected pieces of
text.

---

## 4. Backup Files

When Vim backup settings are enabled, Vim preserves a copy of the previously
saved version of a file.

A backup file may be named:

```text
config.conf~
```

Backup support can be enabled using:

```vim
set backup
set writebackup
```

A backup file protects the previous saved version, but it usually does not
contain changes made after the last successful save.

---

## 5. Automatic Recovery

When Vim detects a swap file, it displays a warning and may present options
such as:

- Open read-only
- Edit anyway
- Recover
- Delete the swap file
- Quit

The recovery option loads the editing state stored in the swap file.

Before recovering, the user should verify that no other running Vim process is
currently editing the same file. Otherwise, recovering or deleting the swap
file could interfere with an active editing session.

---

# Most Reliable Recovery Strategy

The most reliable strategy is to combine multiple recovery mechanisms.

1. Do not immediately delete the swap file.
2. Check whether another Vim process is editing the original file.
3. Attempt swap recovery using:

   ```bash
   vim -r config.conf
   ```

4. Save the recovered content under a different name:

   ```vim
   :write config.conf.recovered
   ```

5. Compare the original and recovered files:

   ```bash
   diff -u config.conf config.conf.recovered
   ```

6. If a backup file exists, compare it too:

   ```bash
   diff -u config.conf~ config.conf.recovered
   ```

7. Replace the original file only after manually verifying the recovered
   contents.
8. Enable persistent undo and backup files for future editing sessions.
9. Store important configuration files in Git or another version-control
   system.

This layered strategy is more reliable than depending on only one feature.
Swap files can recover recent unsaved edits, backups preserve the previous
saved version, undo files preserve edit history, and version control provides
an external known-good copy.