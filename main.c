/*
name:harikrishan
date:11-11-2025
output:
11| Tag   | Value                          |
|-------|--------------------------------|
| TIT2  | Sunny Sunny - Yo Yo Honey Singh - [SongsPk.CC] |
| TPE1  | hk                             |
| TALB  | Yaariyan                       |
| TYER  | comment                        |
| TCON  | Bollywood Music - [SongsPk.CC] |
| COMM  | 2013..                        |
*/
#include <stdio.h>
#include <stdlib.h>
#include "u.h"
#include "e.h"
status check_operation_type(char *argv[], int argc)
{
    if (strcmp(argv[1], "-v") == 0) // view validation
    {
        if (argc > 3)
        {
            return e_unknown;
        }
        return e_suceess; // return sucess
    }
    else if (strcmp(argv[1], "-e") == 0)
    {
        if (argc < 5) // checking parameter
        {
            return e_unknown;
        }
        if (strcmp(argv[3], "-t") == 0)
        {
            return e_failure;
        }
        else if (strcmp(argv[3], "-a") == 0)
        {
            return e_failure;
        }
        else if (strcmp(argv[3], "-A") == 0)
        {
            return e_failure;
        }
        else if (strcmp(argv[3], "-y") == 0)
        {
            return e_failure;
        }
        else if (strcmp(argv[3], "-c") == 0)
        {
            return e_failure;
        }
        else if (strcmp(argv[3], "-g") == 0)
        {
            return e_failure;
        }
    }
    return e_unknown;
}
int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Invaild argument");
        return 0;
    }

    if (strcmp(argv[1], "-h") == 0)
    {
        print_help();
        return 0;
    }

    status ar = check_operation_type(argv, argc);
    if (ar == e_suceess)
    {
        if (view_tag(argv) == e_failure) // calling view function
        {
            printf("Invaild argument1");
            return 0;
        }
    }
    else if (ar == e_failure)
    {
        if (edit(argv) == e_failure1) // calling edit function
        {
            printf("Invaild argument");
            return 0;
        }
    }
    else
    {
        printf("Invaild argument");
        return 0;
    }
}