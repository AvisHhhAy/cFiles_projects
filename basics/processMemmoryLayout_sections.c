# include<stdio.h>
# include <stdlib.h>
int static staticNum = 2; 
int global = 12;

int func(int n){
    return n+1;
}
int main(int argc, char const *argv[])
{
    int localNum = 12;
    int* array = (int*)malloc(4*sizeof(int));
    int* arroffset = array;
    for (int i =0; i <4;i++){
        array[i] = i+1;

    }
    for (int i=0; i <4;i++){
        printf("%dand addr : %d\n ", array[i],&array[i]);

    }


    printf("static num saves in %d ->data\n",&staticNum);

    printf("global num saves in %d -> data\n",&global);
    printf("local num saves in %d -> stack\n",&localNum);
    printf("pointer to array saves in %d -> stack\n",&array);
    printf("the first arr index saves in %d -> stack\n",arroffset);


    printf("array itself saves in %d -> heap\n",array);
    printf("the offset of function is in the text section?%d\n",&func);
    
    printf("the values of the arr:%d,%d,%d,%d\n",*(arroffset),*(arroffset+1),*(arroffset+2),*(arroffset+3));
    
    free(array);
    return 0;
}


