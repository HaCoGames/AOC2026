#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SWITCH_DEC(x) x*10

/// FILEPATH
char *FILEPATH = "./input.txt";

typedef struct 
{
    int number_;
    int count_;
} Entry;


size_t addEntry(Entry **entries, size_t list_size, int number)
{
    bool contained_in_list = false;
    for (int i = 0; i < list_size; i++)
    {
        if (number == (*entries)[i].number_)
        {
            (*entries)[i].count_++;
            contained_in_list = true;
            break;
        }
    }
    if (!contained_in_list)
    {
        *entries = realloc(*entries, ++list_size * sizeof(Entry));
        (*entries)[list_size - 1].count_ = 1;
        (*entries)[list_size - 1].number_ = number;
    }
    return list_size;
}

void sortEntryList(Entry **entries, size_t list_size)
{
    Entry temp_entry;
    for (int i = 0; i < list_size; i++)
        for (int j = i; j < list_size; j++)
            if ((*entries)[i].count_ < (*entries)[j].count_)
            {
                temp_entry.count_ = (*entries)[i].count_;
                temp_entry.number_ = (*entries)[i].number_;

                (*entries)[i].count_ = (*entries)[j].count_;
                (*entries)[i].number_ = (*entries)[j].number_;

                (*entries)[j].count_ = temp_entry.count_;
                (*entries)[j].number_ = temp_entry.number_;
            }
}

int main(void) 
{   
    FILE *file = fopen(FILEPATH, "r");

    if (file == NULL)
    {
        printf("Could not open FILE... %s\n", FILEPATH);
        return 1;
    }

    Entry *entries = (Entry*) calloc(1, sizeof(Entry));
    size_t size = 1;
    size_t size2 = 0;
    
    char *line = malloc(100);
    while (getline(&line, &size2, file) > 0)
    {
        int current = atoi(line);
        size = addEntry(&entries, size, current);
    }

    sortEntryList(&entries, size);

    printf("#1 NUM: %d\n", entries[0].number_);
    printf("#2 NUM: %d\n", entries[1].number_);
    printf("#3 NUM: %d\n", entries[2].number_);

    printf("MULTIPLIED: %d\n", entries[0].number_ * entries[1].number_ * entries[2].number_);

    fclose(file);
    free(entries);
    entries = NULL;

    free(line);
    line = NULL;

    return 0;
}
