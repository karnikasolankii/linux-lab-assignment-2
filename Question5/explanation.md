# Question 5 - Explanation

## Command 1

I created the recovery strategy document, command file, explanation file,
output file, sample configuration file, and screenshots directory required for
the submission.

## Command 2

I created a sample configuration file and displayed its contents. This file was
used to demonstrate Vim recovery-related commands.

## Command 3

I displayed the installed Vim version and confirmed that the Vim editor was
available on the system.

## Command 4

I inspected the current Vim settings for swap files, backup files, write
backups, and persistent undo. The output showed which recovery mechanisms were
enabled or disabled in the current configuration.

## Command 5

I used `vim -r config.conf` to demonstrate Vim's swap-file recovery command. If
no swap file exists, Vim reports that no recovery file was found.

## Command 6

I listed all files, including hidden files. Vim swap files normally begin with
a dot and can therefore be identified using `ls -la`.

## Command 7

I displayed Vim registers using the `:registers` command. Registers store
copied, deleted, and changed text and may help recover individual fragments.

## Command 8

I temporarily enabled backup files, write backups, and persistent undo in the
current Vim session. These settings improve protection against accidental data
loss and editor crashes.