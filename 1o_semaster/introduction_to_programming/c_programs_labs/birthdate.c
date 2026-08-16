#include <stdio.h>

int main () {
    int dd = 10;
    int mm = 03;
    int yyyy = 2006;
    int nyyyy;
    int nmm;
    int iday;
    if (mm <= 2){
     nyyyy = yyyy - 1;
     nmm = 0;
     }
   else {
    nyyyy = yyyy;
    nmm = (4 * mm + 23) / 10;
   }
   iday = 365 * yyyy + dd + 31 * (mm - 1) - nmm + (nyyyy / 4) - (((nyyyy / 100 + 1) * 3) / 4);
   iday %= 7;
   switch (iday) {
     case 0:
       printf ("day = Saturday\n");
       break;
     case 1:
       printf ("day = Sunday\n");
       break;
     case 2:
      printf ("day = Monday\n");
      break;
     case 3:
      printf ("day = Tuesday\n");
      break;
     case 4:
      printf ("day = Wednesday\n");
      break;
     case 5:
      printf ("day = Thursday\n");
      break;
     case 6:
      printf ("day = Friday\n");
      break;
    }
   return 0; 
    
}
