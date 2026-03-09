#include "e.h"
Tag1 *create1()
{
    Tag1 *data = (Tag1 *)malloc(sizeof(Tag1)); // dynamic memory allocation
    if (data)
    {
        return data; // return data pointer
    }
    return NULL;
}
status1 read_validate(char *name[])
{
    if (strcmp(strstr(name[2], "."), ".mp3") == 0) // checking validation
    {
        return e_suceess1;
    }
    return e_failure1;
}
status1 open_file_e(char *arr[], Tag1 *ptr)
{
    ptr->file = arr[2];
    ptr->f_name = fopen(ptr->file, "rb"); // pointer of read mode
    ptr->file1 = "output.mp3";
    ptr->f_name1 = fopen(ptr->file1, "wb"); // pointer of write mode

    strcpy(ptr->arr, arr[4]); // coying the content
    return e_suceess1;
}
status1 skip_header1(Tag1 *ptr) // skipping header
{
    unsigned char arr[10];
    fread(arr, 1, 10, ptr->f_name);
    fwrite(arr, 1, 10, ptr->f_name1);
    // printf("%c", arr[0]);
    return e_suceess1;
}
status1 remain(Tag1 *ptr) // writing data to file
{
    char ch;
    while (fread(&ch, 1, 1, ptr->f_name) == 1)
    {
        fwrite(&ch, 1, 1, ptr->f_name1);
    }
    fullcopy(ptr);
    return e_suceess1;
}
status1 edit(char *arr[]) // we calling the function
{
    Tag1 *data = create1();
    if (read_validate(arr) != e_suceess1)
    {
        return e_failure1;
    }
    if (open_file_e(arr, data) != e_suceess1)
    {
        e_failure1;
    }
    if (skip_header1(data) != e_suceess1)
    {
        return e_failure1;
    }
    if (strcmp(arr[3], "-t") == 0)
    {
        edit_tag_t(data);
    }
    if (strcmp(arr[3], "-a") == 0)
    {
        edit_tag_a(data);
    }
    if (strcmp(arr[3], "-A") == 0)
    {
        edit_tag_A(data);
    }
    if (strcmp(arr[3], "-y") == 0)
    {
        edit_tag_y(data);
    }
    if (strcmp(arr[3], "-c") == 0)
    {
        edit_tag_c(data);
    }
    if (strcmp(arr[3], "-g") == 0)
    {
        edit_tag_g(data);
    }

    if (remain(data) == e_suceess1)
    {

        printf("Title modification done\n");
    }

    return e_suceess1;
}
status1 edit_tag_t(Tag1 *ptr) // calling edition
{
    return edit_tag(ptr, "TIT2");
}
status1 edit_tag_a(Tag1 *ptr) // calling edition
{
    return edit_tag(ptr, "TPE1");
}
status1 edit_tag_A(Tag1 *ptr) // calling edition
{
    return edit_tag(ptr, "TALB");
}
status1 edit_tag_y(Tag1 *ptr) // calling edition
{
    return edit_tag(ptr, "TYER");
}
status1 edit_tag_c(Tag1 *ptr) // calling edition
{
    return edit_tag(ptr, "TCON");
}
status1 edit_tag_g(Tag1 *ptr) // calling edition
{
    return edit_tag(ptr, "COMM");
}
status1 edit_tag(Tag1 *ptr, char *temp) // edit content based on tag
{
    int i = 0;
    while (i < 6)
    {

        char frame[10];
        if (fread(frame, 1, 10, ptr->f_name) != 10)
            break;

        char frame_id[5];
        for (int i = 0; i < 4; i++)
            frame_id[i] = frame[i];
        frame_id[4] = '\0';
        //  printf("%s\n", frame_id);
        unsigned int size = ((unsigned char)frame[4] << 24) |
                            ((unsigned char)frame[5] << 16) |
                            ((unsigned char)frame[6] << 8) |
                            ((unsigned char)frame[7]);

        if (strcmp(frame_id, temp) == 0)
        {
            fwrite(frame_id, 1, 4, ptr->f_name1);
            int newlen = strlen(ptr->arr) + 1;
            unsigned char size_bytes[4];
            size_bytes[0] = (newlen >> 24) & 0xFF;
            size_bytes[1] = (newlen >> 16) & 0xFF;
            size_bytes[2] = (newlen >> 8) & 0xFF;
            size_bytes[3] = (newlen) & 0xFF;
            fwrite(size_bytes, 1, 4, ptr->f_name1);
            fwrite(&frame[8], 1, 2, ptr->f_name1);
            fseek(ptr->f_name, size, SEEK_CUR);
            unsigned char enc = 0;
            fwrite(&enc, 1, 1, ptr->f_name1);

            fwrite(ptr->arr, 1, strlen(ptr->arr), ptr->f_name1);
            return e_suceess1;
        }
        else
        {
            fwrite(&frame[0], 1, 10, ptr->f_name1);
            unsigned char arr[size];
            fread(arr, 1, size, ptr->f_name);
            fwrite(arr, 1, size, ptr->f_name1);
        }
        i++;
    }

    return e_failure1;
}
status1 fullcopy(Tag1 *ptr) // calling full data to file
{
    pclose(ptr->f_name);
    pclose(ptr->f_name1);
    ptr->f_last = fopen(ptr->file, "wb");
    ptr->f_first = fopen(ptr->file1, "rb");
    char ch;

    while (fread(&ch, 1, 1, ptr->f_first) == 1)
    {
        if (fwrite(&ch, 1, 1, ptr->f_last) != 1)
        {
            return e_failure1;
        }
    }
}
