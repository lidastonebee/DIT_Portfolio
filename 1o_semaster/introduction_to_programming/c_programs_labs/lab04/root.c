#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

int main() {
    long curtime = time (NULL);
    srand ((unsigned int) curtime);
    double a = (double) rand() / RAND_MAX ;
    double b = (double) rand() / RAND_MAX ;
    double c = (double) rand() / RAND_MAX ;
    float D , x , x1 , x2 ;
    if ( a == 0 ) {
       if ( b != 0 ) {
          x = - c / b ;
          printf ( " x = %4.3f\n" , x ) ;
       }
       else {
          if ( c == 0 ) {
             printf ( "indefinite equation\n" ) ;
          }
          else {
             printf ( "impossible equation\n" ) ;
          }
       }
    }
    else {
         D = b * b - 4 * a * c ;
         if ( D > 0 ) {
            x1 = ( - b + sqrt ( D ) ) / ( 2 * a ) ;
            x2 = ( - b - sqrt ( D ) ) / ( 2 * a ) ;
            printf ( " x1 = %4.3f , x2 =  %4.3f\n" , x1 , x2 ) ;
         }
         else if ( D == 0 ) {
           x = - b / ( 2 * a ) ;
           printf ( " x = %4.3f ( double solution )\n" , x ) ;
         }
         else {
           //x1 = - b / ( 2 * a ) + sqrt ( - D ) / ( 2 * a ) ;
           //x2 = - b / ( 2 * a ) - sqrt ( - D ) / ( 2 * a ) ;
           float y = - b / ( 2 * a ) ;
           x1 = sqrt ( - D ) / ( 2 * a ) ;
           x2 = sqrt ( - D ) / ( 2 * a ) ;
           printf ( " x1 = %4.3f + %4.3fi , x2 =  %4.3f - %4.3fi\n" , y , x1 , y , x2 ) ;
         }
    }
    return 0 ;
}
