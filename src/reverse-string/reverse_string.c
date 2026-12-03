// reverse_string.c

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

typedef enum {
    REV_OK = 0,
    REV_NULL_SRC,
    REV_NULL_DEST,
    REV_SIZE_MISMATCH,
} Reverse_String_Result;

Reverse_String_Result reverse_string(const char* src, char* dest, size_t dest_size)
{
    if (src == NULL) {
        fprintf(stderr, "Source string is null.");
        return REV_NULL_SRC;
    }

    if (dest == NULL) {
        fprintf(stderr, "Destination string is null.\n");
        return REV_NULL_DEST;
    }

    const size_t src_len = strlen(src);

    if (src_len != dest_size - 1) {
        fprintf(stderr, "Length of the source string and destination does not match. Length of source is %zu and destination is %zu.\n",
               src_len, dest_size - 1);
        return REV_SIZE_MISMATCH;
    }

    for (size_t i = 0; i < src_len; i++) {
        const size_t low = i;
        const size_t high = src_len - 1 - i;

        dest[low] = src[high];
    }

    dest[src_len] = '\0';

    return REV_OK;
}

void test(Reverse_String_Result rev_fun(const char*, char*, size_t), const char* src, const char* expected)
{
    const size_t dest_size = strlen(src) + 1;
    char* dest = (char*) malloc(sizeof(char) * dest_size); // +1 for the null terminator
    if (dest == NULL) {
        fprintf(stderr, "Unable to get memory to allocate a new string.\n");
        return;
    }

    rev_fun(src, dest, dest_size);

    if (strcmp(dest, expected) != 0) {
        printf("Expected reversed string to be `%s` but got `%s` instead.\n", expected, dest);
    }

    free(dest);
}

int reverse_string2(const char* src, char** dest)
{
    *dest = NULL; // Init dest, removes dependency on external code

    if (src == NULL) {
        fprintf(stderr, "String source is null.\n");
        return 1;
    }

    const size_t src_len = strlen(src);
    const size_t dest_len = src_len + 1;

    // Allocates a local buffer
    char* buff = calloc(dest_len, sizeof(char));
    if (buff == NULL) {
        fprintf(stderr, "Error to init destination buffer for the reverse string: Could not allocate memory.\n");
        return 1;
    }

    // Adds the data from src to the local buffer in reversed position
    for (size_t i = 0; i < src_len; i++) {
        const size_t rev_i = dest_len - i - 2;
        buff[rev_i] = src[i];
    }

    // Add the closing character to c_string
    buff[dest_len - 1] = '\0';

    *dest = buff;

    return 0;
}

void test2(int reverse_function(const char* src, char** dest), const char* src, const char* expected)
{
    char* dest = NULL;
    int result = reverse_function(src, &dest); // Allocation happens inside the function

    if (result != 0) {
        printf("Error reversing the string: function returned with code %d\n", result);
        return;
    }

    if (dest == NULL) {
        printf("Error reversing the string. Dest is NULL\n");
        return;
    }

    if (strcmp(dest, expected) != 0) {
        printf("Expected reversed string to be \"%s\" but got \"%s\" instead.\n", expected, dest);
    }

    free(dest);
}

int main(void)
{
    test(reverse_string, "a", "a");
    test(reverse_string, "", "");
    test(reverse_string, "ab", "ba");

    test(reverse_string, "hello", "olleh");
    test(reverse_string, "foobar", "raboof");
    test(reverse_string, "racecar", "racecar");
    test(reverse_string, "this is my super long string", "gnirts gnol repus ym si siht");

    test(reverse_string, "12345", "54321");
    test(reverse_string, "123456", "654321");

    test2(reverse_string2, "a", "a");
    test2(reverse_string2, "", "");
    test2(reverse_string2, "ab", "ba");

    test2(reverse_string2, "hello", "olleh");
    test2(reverse_string2, "foobar", "raboof");
    test2(reverse_string2, "racecar", "racecar");
    test2(reverse_string2, "this is my super long string", "gnirts gnol repus ym si siht");

    test2(reverse_string2, "12345", "54321");
    test2(reverse_string2, "123456", "654321");

    return 0;
}
