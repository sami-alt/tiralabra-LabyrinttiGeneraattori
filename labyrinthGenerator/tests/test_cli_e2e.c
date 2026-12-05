#define _POSIX_C_SOURCE 200809L

#include "unity.h"

#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define OUTPUT_CAPACITY 4096

void setUp(void) {}
void tearDown(void) {}

static int run_cli(char *const args[], char *output, size_t output_capacity) {
    int pipe_fds[2];
    if (pipe(pipe_fds) != 0) {
        return -1;
    }

    pid_t child = fork();
    if (child < 0) {
        close(pipe_fds[0]);
        close(pipe_fds[1]);
        return -1;
    }

    if (child == 0) {
        close(pipe_fds[0]);
        if (dup2(pipe_fds[1], STDOUT_FILENO) < 0 ||
            dup2(pipe_fds[1], STDERR_FILENO) < 0) {
            _exit(126);
        }
        close(pipe_fds[1]);
        execv(args[0], args);
        _exit(127);
    }

    close(pipe_fds[1]);
    size_t output_length = 0;
    int output_overflow = 0;
    char discarded[256];
    for (;;) {
        char *destination = discarded;
        size_t bytes_to_read = sizeof(discarded);
        if (output_length + 1 < output_capacity) {
            destination = output + output_length;
            bytes_to_read = output_capacity - output_length - 1;
        } else {
            output_overflow = 1;
        }

        ssize_t bytes_read = read(pipe_fds[0], destination, bytes_to_read);
        if (bytes_read < 0) {
            if (errno == EINTR) {
                continue;
            }
            close(pipe_fds[0]);
            int status;
            while (waitpid(child, &status, 0) < 0 && errno == EINTR) {
            }
            return -1;
        }
        if (bytes_read == 0) {
            break;
        }
        if (destination != discarded) {
            output_length += (size_t)bytes_read;
        }
    }
    close(pipe_fds[0]);
    output[output_length] = '\0';

    int status;
    pid_t waited;
    do {
        waited = waitpid(child, &status, 0);
    } while (waited < 0 && errno == EINTR);
    if (waited < 0 || !WIFEXITED(status)) {
        return -1;
    }
    if (output_overflow) {
        return -1;
    }
    return WEXITSTATUS(status);
}

void test_cli_generates_repeatable_grid_with_requested_dimensions(void) {
    char *args[] = {"./labyrinth", "10", "40", "25", "3", "123", NULL};
    char first_output[OUTPUT_CAPACITY];
    char second_output[OUTPUT_CAPACITY];

    int first_status = run_cli(args, first_output, sizeof(first_output));
    int second_status = run_cli(args, second_output, sizeof(second_output));

    TEST_ASSERT_EQUAL_INT(0, first_status);
    TEST_ASSERT_EQUAL_INT(0, second_status);
    TEST_ASSERT_EQUAL_STRING(first_output, second_output);

    size_t offset = 0;
    int room_count = 0;
    for (int y = 0; y < 25; y++) {
        int row_width = 0;
        while (first_output[offset] != '\n' && first_output[offset] != '\0') {
            char cell = first_output[offset++];
            TEST_ASSERT_TRUE(cell == '#' || cell == ' ' || cell == 'O');
            room_count += cell == 'O';
            row_width++;
        }
        TEST_ASSERT_EQUAL_INT(40, row_width);
        TEST_ASSERT_EQUAL_CHAR('\n', first_output[offset]);
        offset++;
    }

    TEST_ASSERT_EQUAL_INT(10, room_count);
    TEST_ASSERT_EQUAL_CHAR('\0', first_output[offset]);
}

void test_cli_rejects_invalid_argument(void) {
    char *args[] = {"./labyrinth", "0", NULL};
    char output[OUTPUT_CAPACITY];

    int status = run_cli(args, output, sizeof(output));

    TEST_ASSERT_NOT_EQUAL(0, status);
    TEST_ASSERT_NOT_NULL(strstr(output, "Usage:"));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_cli_generates_repeatable_grid_with_requested_dimensions);
    RUN_TEST(test_cli_rejects_invalid_argument);
    return UNITY_END();
}
