#ifndef e_h
#define e_h
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct
{
    char *file;
    FILE *f_name;
    FILE *f_last;
    char *file1;
    FILE *f_name1;
    char arr[100];
    FILE *f_first;

} Tag1;
typedef enum
{
    e_suceess1,
    e_failure1,
    e_unknown1
} status1;
status1 edit(char *name[]);
status1 edit_tag_t(Tag1 *ptr);
status1 edit_tag_a(Tag1 *ptr);
status1 edit_tag_A(Tag1 *ptr);
status1 edit_tag_y(Tag1 *ptr);
status1 edit_tag_c(Tag1 *ptr);
status1 edit_tag_g(Tag1 *ptr);
status1 open_file_e(char *arr[], Tag1 *ptr);
status1 skip_header1(Tag1 *ptr);
Tag1 *create1();
status1 remain(Tag1 *ptr);
status1 read_validate(char *name[]);
status1 edit_tag(Tag1 *ptr, char *temp);
status1 fullcopy(Tag1 *ptr);

#endif