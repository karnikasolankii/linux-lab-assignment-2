#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define FILE_NAME "employees.dat"
#define NAME_SIZE 30

struct Employee {
    int id;
    char name[NAME_SIZE];
    double salary;
};

int write_complete(int fd, const void *buffer, size_t size)
{
    const char *data = buffer;
    size_t total_written = 0;

    while (total_written < size) {
        ssize_t result = write(
            fd,
            data + total_written,
            size - total_written
        );

        if (result == -1) {
            if (errno == EINTR) {
                continue;
            }

            return -1;
        }

        total_written += (size_t)result;
    }

    return 0;
}

int read_complete(int fd, void *buffer, size_t size)
{
    char *data = buffer;
    size_t total_read = 0;

    while (total_read < size) {
        ssize_t result = read(
            fd,
            data + total_read,
            size - total_read
        );

        if (result == -1) {
            if (errno == EINTR) {
                continue;
            }

            return -1;
        }

        if (result == 0) {
            return 1;
        }

        total_read += (size_t)result;
    }

    return 0;
}

off_t get_record_offset(int record_number)
{
    return (off_t)record_number * sizeof(struct Employee);
}

int main(void)
{
    struct Employee employees[3] = {
        {101, "Aarav", 45000.00},
        {102, "Meera", 52000.00},
        {103, "Kabir", 48000.00}
    };

    int fd = open(
        FILE_NAME,
        O_CREAT | O_RDWR | O_TRUNC,
        S_IRUSR | S_IWUSR
    );

    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < 3; i++) {
        if (
            write_complete(
                fd,
                &employees[i],
                sizeof(struct Employee)
            ) == -1
        ) {
            perror("write");
            close(fd);
            return EXIT_FAILURE;
        }
    }

    printf("Three employee records were written successfully.\n");

    struct Employee updated_employee = {
        102,
        "Meera",
        60000.00
    };

    if (
        lseek(
            fd,
            get_record_offset(1),
            SEEK_SET
        ) == (off_t)-1
    ) {
        perror("lseek");
        close(fd);
        return EXIT_FAILURE;
    }

    if (
        write_complete(
            fd,
            &updated_employee,
            sizeof(struct Employee)
        ) == -1
    ) {
        perror("write update");
        close(fd);
        return EXIT_FAILURE;
    }

    printf("Employee record 2 was updated successfully.\n");

    struct Employee retrieved_employee;

    if (
        lseek(
            fd,
            get_record_offset(1),
            SEEK_SET
        ) == (off_t)-1
    ) {
        perror("lseek");
        close(fd);
        return EXIT_FAILURE;
    }

    int read_result = read_complete(
        fd,
        &retrieved_employee,
        sizeof(struct Employee)
    );

    if (read_result != 0) {
        if (read_result == -1) {
            perror("read");
        } else {
            fprintf(stderr, "Unexpected end of file.\n");
        }

        close(fd);
        return EXIT_FAILURE;
    }

    printf("\nRetrieved Employee Record\n");
    printf("-------------------------\n");
    printf("ID     : %d\n", retrieved_employee.id);
    printf("Name   : %s\n", retrieved_employee.name);
    printf("Salary : %.2f\n", retrieved_employee.salary);

    if (close(fd) == -1) {
        perror("close");
        return EXIT_FAILURE;
    }

    printf("\nFile descriptor closed successfully.\n");

    return EXIT_SUCCESS;
}