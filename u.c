#include "u.h"
#include "e.h"
#include <stdio.h>

void print_help(void)
{
    printf("Help menu for MP3 Tag Reader and Editor\n\n");

    printf("Usage:\n");
    printf("  ./mp3_tag_reader -v <mp3_file>\n");
    printf("      View MP3 tags\n\n");

    printf("  ./mp3_tag_reader -e <mp3_file> <modifier> <tag>\n");
    printf("      Edit MP3 tags\n\n");

    printf("Modifiers:\n");
    printf("  -t   Modify Title\n");
    printf("  -T   Modify Track\n");
    printf("  -a   Modify Artist\n");
    printf("  -A   Modify Album\n");
    printf("  -y   Modify Year\n");
    printf("  -c   Modify Comment\n");
    printf("  -g   Modify Genre\n");
}

Tag *create()
{
    Tag *data = (Tag *)malloc(sizeof(Tag)); // creating dymamiccally
    data->title = NULL;
    return data;
}
void print(char *ptr, int size)
{
    for (size_t i = 0; i < size; i++)
    {
        printf("%c", *(ptr + i)); // printing value
    }
}
status Read_and_validate_for_view(char *argv[])
{
    if (strcmp(strstr(argv[2], "."), ".mp3") == 0) // checking valid file or not
    {
        return e_suceess;
    }
    return e_failure1;
}
status check_the_ID3_tag(char arr[])
{
    if (strncmp(arr, "ID3", 3) == 0) // checking id3 file or not
    {
        return e_suceess;
    }
    return e_failure;
}
status open_files(char *name, Tag *fname) // open the file using fopen
{
    fname->file = name;
    fname->f_name = fopen(fname->file, "rb");
    if (fname->f_name == NULL)
    {
        return e_failure;
    }
    return e_suceess;
}
status skip_header(FILE *name) // we will skiping the header
{
    char arr[10];
    fread(arr, 1, 10, name);
    if (check_the_ID3_tag(arr) != e_suceess)
    {
        return e_failure;
    }
    return e_suceess;
}
status read_and_print(FILE *p, Tag *ptr) // printing value
{
    int i = 0;

    while (i < 6)
    {
        char frame[10];
        if (fread(frame, 1, 10, p) != 10)
            break;

        char frame_id[5];
        for (int i = 0; i < 4; i++)
            frame_id[i] = frame[i];
        frame_id[4] = '\0';
        unsigned int size = ((unsigned char)frame[4] << 24) |
                            ((unsigned char)frame[5] << 16) |
                            ((unsigned char)frame[6] << 8) |
                            ((unsigned char)frame[7]);
        // printf("-->%d\n", size);
        ptr->datasize = size;

        if (size == 0)
            continue;

        char *data = malloc(size + 1); // creating the malloc() function using file
        if (!data)
            break;

        if (fread(data, 1, size, p) != size)
        {
            free(data);
            break;
        }
        data[size] = '\0';
        if (i == 0)
        {
            ptr->title = malloc(100);
            strcpy(ptr->title, data + 1);
        }
        else if (i == 1)
        {

            ptr->artist = malloc(100);
            strcpy(ptr->artist, data + 1);
        }
        else if (i == 2)
        {
            ptr->album = malloc(100);
            strcpy(ptr->album, data + 1);
        }
        else if (i == 3)
        {
            ptr->year = malloc(100);
            strcpy(ptr->year, data + 1);
        }
        else if (i == 4)
        {
            ptr->comment = malloc(100);
            strcpy(ptr->comment, data + 1);
        }
        else if (i == 5)
        {
            ptr->genre = malloc(100);
            memcpy(ptr->genre, data + 1, size - 1);
            ptr->genre[size - 1] = '\0';
        }
        free(data);
        i++;
    }
    // printf("done");
    return e_suceess;
}
status display(Tag *ptr) // we use display using print the content
{
    int i; // Declare loop variable here for C89 compatibility

    // Print header of the table
    printf("| %-5s | %-30s |\n", "Tag", "Value");
    printf("|-------|--------------------------------|\n");

    // Print each tag value row
    printf("| %-5s | %-30s |\n", "TIT2", ptr->title ? ptr->title : "");
    printf("| %-5s | %-30s |\n", "TPE1", ptr->artist ? ptr->artist : "");
    printf("| %-5s | %-30s |\n", "TALB", ptr->album ? ptr->album : "");
    printf("| %-5s | %-30s |\n", "TYER", ptr->year ? ptr->year : "");
    printf("| %-5s | %-30s |\n", "TCON", ptr->comment ? ptr->comment : "");

    // For COMM, print the bytes using helper print function
    printf("| %-5s | ", "COMM");
    if (ptr->genre && ptr->datasize > 0)
    {
        // Print genre content within the table cell width
        // Print genre bytes as characters here
        for (i = 0; i < ptr->datasize && i < 30; i++)
        {
            char c = ptr->genre[i];
            if (c >= 32 && c <= 126)
                putchar(c);
            else
                putchar('.');
        }
    }
    printf("%*s", 30 - (ptr->datasize > 30 ? 30 : ptr->datasize), " ");
    printf("|\n");

    // Free allocated memory
    free(ptr->title);
    free(ptr->artist);
    free(ptr->album);
    free(ptr->year);
    free(ptr->comment);
    free(ptr->genre);
    return e_suceess;
}
status view_tag(char *arr[]) // calling all the function
{
    Tag *name = create();
    if (Read_and_validate_for_view(arr) != e_suceess)
    {
        return e_failure;
    }
    printf("1");
    if (open_files(arr[2], name) != e_suceess)
    {
        return e_failure;
    }
    printf("1");
    if (skip_header(name->f_name) != e_suceess)
    {
        return e_failure;
    }
    if (read_and_print(name->f_name, name) != e_suceess)
    {
        return 0;
    }
    if (display(name) != e_suceess)
    {
        return e_failure;
    }
    return e_suceess;
}
