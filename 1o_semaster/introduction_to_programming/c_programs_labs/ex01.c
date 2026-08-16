#include <stdio.h>


int main (void) {
    int i = 1 ;
    long long sum = 0 ;
    while ( i <= 10000000 ) {
          sum +=  i ; /* sum = sum + i */
          i++ ; /* i = i + 1 */
    }
    printf ( "Sum = %lld\n" , sum ) ;
    return 0 ;
}

