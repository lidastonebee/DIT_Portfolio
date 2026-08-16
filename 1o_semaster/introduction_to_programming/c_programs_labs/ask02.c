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
          printf ( " x = %f\n" , x ) ;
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
            printf ( " x1 = %f , x2 =  %f\n" , x1 , x2 ) ;
         }
         else if ( D == 0 ) {
           x = - b / ( 2 * a ) ;
           printf ( " x = %f ( double solution )\n" , x ) ;
         }
         else {
           printf ( "impossible equation in R\n" ) ;
         }
    }
    return 0 ;
}
// + migadikes rizes
//1.5 ask apo fylladio
