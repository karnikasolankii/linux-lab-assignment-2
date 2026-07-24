# Question 3 - Explanation

## Command 1

I created the C source file, the command and explanation documents, the output file, and the screenshots directory required for the submission.

## Command 2

I compiled the C program with warning options enabled. The absence of compiler errors and warnings confirmed that the source code compiled successfully.

## Command 3

I executed the program. It created a binary employee file, wrote three fixed-size employee records, updated the second record, and retrieved that record efficiently.

## Command 4

I executed the program again and redirected its standard output into `output.txt` using the `>` redirection operator.

## Command 5

I displayed `output.txt` to verify that the program output had been stored correctly.

## Command 6

I inspected the employee data file and its permissions. The `rw-------` permissions showed that only the file owner could read or modify it.

## Command 7

I checked the file type of `employees.dat`. It was reported as a data file because employee structures were stored in binary form.




# Role of Linux System Calls

## open()

The `open()` system call creates or opens the employee data file and returns a file descriptor. `O_CREAT` creates the file, `O_RDWR` permits both reading and writing, and `O_TRUNC` removes any previous contents.

## write()

The `write()` system call stores employee structures as bytes in the file. The helper function repeatedly calls `write()` to handle partial writes and interrupted system calls safely.

## lseek()

The `lseek()` system call moves the file offset directly to a chosen employee record. Since every record has a fixed size, its location is calculated as:

`record number × sizeof(struct Employee)`

This allows a specific employee to be updated without rewriting the complete file.

## read()

The `read()` system call retrieves a record from the current file offset. The helper function ensures that the complete employee structure is read.

## close()

The `close()` system call releases the file descriptor and the kernel resources associated with the open file.

# Efficient Record Access

The program stores records using a fixed-size structure. It can therefore calculate the exact byte offset of any record and use `lseek()` to access it directly. This provides efficient random access for updating and retrieving records.