//Searching a File Using Multiple Threads



#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

struct Shared
{
    char** lines;
    int total_lines;
    char* search;
    int found;
    pthread_mutex_t mutex;
};

struct Data
{
    int start;
    int end;
    struct Shared* shared;
};

void* search_file(void* arg)
{
    struct Data* d = (struct Data*)arg;

    struct Shared* s = d->shared;

    for (int i = d->start; i < d->end; i++)
    {
        pthread_mutex_lock(&s->mutex);

        if (s->found)
        {
            pthread_mutex_unlock(&s->mutex);
            break;
        }

        pthread_mutex_unlock(&s->mutex);

        char* pos = strstr(s->lines[i], s->search);

        if (pos != NULL)
        {
            pthread_mutex_lock(&s->mutex);

            if (!s->found)
            {
                s->found = 1;

                int column = (int)(pos - s->lines[i]) + 1;

                printf("String found!\n");
                printf("Line number: %d\n", i + 1);
                printf("Column number: %d\n", column);
            }

            pthread_mutex_unlock(&s->mutex);

            break;
        }
    }

    return NULL;
}

int main(int argc, char* argv[])
{
    if (argc != 4)
    {
        printf("Usage: ./task3 filename N string\n");
        return 1;
    }

    char* filename = argv[1];

    int nthreads = atoi(argv[2]);

    char* search = argv[3];

    if (nthreads <= 0 || strlen(search) == 0)
    {
        printf("Invalid input!\n");
        return 1;
    }

    FILE* fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("Cannot open file\n");
        return 1;
    }

    char** lines = NULL;

    int count = 0;
    int capacity = 0;

    char* buffer = NULL;
    size_t length = 0;

    while (getline(&buffer, &length, fp) != -1)
    {
        if (count == capacity)
        {
            int new_capacity = capacity == 0 ? 10 : capacity * 2;

            char** temp = realloc(
                lines,
                new_capacity * sizeof(char*)
            );

            if (temp == NULL)
            {
                printf("Memory allocation failed\n");
                return 1;
            }

            lines = temp;
            capacity = new_capacity;
        }

        lines[count] = malloc(strlen(buffer) + 1);

        if (lines[count] == NULL)
        {
            printf("Memory allocation failed\n");
            return 1;
        }

        strcpy(lines[count], buffer);

        count++;
    }

    free(buffer);
    fclose(fp);

    struct Shared shared;

    shared.lines = lines;
    shared.total_lines = count;
    shared.search = search;
    shared.found = 0;

    pthread_mutex_init(&shared.mutex, NULL);

    pthread_t* threads = malloc(nthreads * sizeof(pthread_t));

    struct Data* data = malloc(nthreads * sizeof(struct Data));

    if (threads == NULL || data == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    int lines_per_thread = count / nthreads;

    for (int i = 0; i < nthreads; i++)
    {
        data[i].start = i * lines_per_thread;

        if (i == nthreads - 1)
        {
            data[i].end = count;
        }
        else
        {
            data[i].end = (i + 1) * lines_per_thread;
        }

        data[i].shared = &shared;

        pthread_create(
            &threads[i],
            NULL,
            search_file,
            &data[i]
        );
    }

    for (int i = 0; i < nthreads; i++)
    {
        pthread_join(threads[i], NULL);
    }

    if (!shared.found)
    {
        printf("String not found in file\n");
    }

    pthread_mutex_destroy(&shared.mutex);

    for (int i = 0; i < count; i++)
    {
        free(lines[i]);
    }

    free(lines);
    free(threads);
    free(data);

    return 0;
}
