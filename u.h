#ifndef u_h
#define u_h
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef struct
{
    char *file;
    FILE *f_name;
    char *title;
    char *artist;
    char *album;
    char *year;
    char *comment;
    char *genre;
    unsigned int datasize;
} Tag;
typedef enum
{
    e_suceess,
    e_failure,
    e_unknown
} status;
status check_operation_type(char *argv[], int argc);
status Read_and_validate_for_view(char *argv[]);
status open_files(char *name, Tag *fname);
status check_the_ID3_tag(char arr[]);
status skip_header(FILE *name);
status read_and_print(FILE *p, Tag *ptr);
status view_tag(char *arr[]);
Tag *create();
status help();
status display(Tag *ptr);
void print(char *ptr, int size);
void print_help();
#endif