# include <stdlib.h>
# include <stdio.h>

int main(int argc, char const *argv[])
{
    if (argc - 1 != 1)
    {
        printf("Incorrect number of arguments!!!\n");
        return 0;
    }
    int id = atoi(argv[1]);
    printf("Got %d as argument\n", id);
    return 1;
}
