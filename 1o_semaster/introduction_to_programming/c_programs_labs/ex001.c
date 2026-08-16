#include <stdio.h>
# define N 100000000

int main (void) {
    int i = 1 ;
    long long sum = 0 ;
    for ( i = 1 ; i <= N ; i++ ) {
        sum += i ;
    }
    printf ( "Sum = %lld\n" , sum ) ;
    return 0 ;
}
