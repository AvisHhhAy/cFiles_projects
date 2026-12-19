# include <stdio.h>




int main(int argc, char const *argv[])
{
    for(int i=0; i <4; i++){
        for (int a = 0; a<1000; a++){
            printf("thread number : %d , var : %d\n" , i , a  );
        }
    }
    return 0;
}