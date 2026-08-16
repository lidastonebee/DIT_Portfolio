# The Best GPS - Solving the Travelling Salesman Problem - jabbamaps 

## Table of Contents
- [Description](#description)
- [Build And Dependencies](#build-and-dependencies)
- [Usage](#usage)
- [Demo](#demo)
- [Technical Details](#technical-details)

## Description

This program read a map with the distances of all pairs of cities that we want to visit and it calculates the least cost path for us, easy, fast and above all completely free!

## Build And Dependencies

In order to run the project you will need the necessary tools: (1) `gcc` and (2) `libgcc-multilib` so as to compile it in 32-bits systems.
In order to install them in Ubuntu system, you run:
```ssh
apt-get install gcc gcc-multilib
```

In order to compile the project, you run:

```ssh
gcc -m32 -Ofast -Wall -Wextra -Werror -pedantic -o jabbamaps jabbamaps.c
```
## Usage

* In order to run the project, we run it with one exactly argument. An example follows:
```
$ ./jabbamaps <filename>
```

* If the
program is executed with arguments that do not follow the above predeletion, it must print a corresponding message and returns with exit code `1`.

* The map data file will have a pair of cities on each line
and then their distance. Specifically, each line will
be in the form of `city1-city2: distance`, where city1 and city2 are the pair
of cities and distance is their distance. The names of the cities will not have the characters `-` or `:` and their distance will always be an integer.

* The first city that we will read on the map we want to be the first city from
which we will start our route. The total cost should not include the cost of returning to our first city.

* The distances of the cities shall not exceed 2^31.

* The cities we will have to visit will not be more than 64.

* The root must visit each city exactly once.

* The execution of the program should take no more than 30 seconds.


## Demo

Some examples of running the program follow

```ssh
$  cat map7.txt
Athens-Thessaloniki: 501
Athens-Ioannina: 422
Athens-Patras: 224
Patras-Thessaloniki: 468
Patras-Ioannina: 223
Thessaloniki-Ioannina: 261
Amfissa-Patras: 122
Athens-Amfissa: 211
Ioannina-Amfissa: 316
Amfissa-Thessaloniki: 360
Volos-Amfissa: 189
Volos-Thessaloniki: 211
Athens-Volos: 328
Ioannina-Volos: 246
Volos-Patras: 307
Trikala-Volos: 123
Trikala-Thessaloniki: 213
Trikala-Athens: 316
Trikala-Amfissa: 175
Trikala-Ioannina: 128
Trikala-Patras: 295
$  ./jabbamaps map7.txt
We will visit the cities in the following order:
Athens -(211)-> Amfissa -(122)-> Patras -(223)-> Ioannina -(128)-> Trikala -(123)-> Volos -(211)-> Thessaloniki
Total cost: 1018
$ echo $?
0
$ time  ./jabbamaps tatooine.txt
We will visit the cities in the following order:
Republic City -(12)-> Coronet City -(53)-> Hanna City -(50)-> Sern Prime -(52)-> Galactic City -(29)-> Capital City (Lothal City) -(53)-> Mos Espa -(65)-> Canto Bight -(32)-> Mos Pelgo -(45)-> Lessu -(44)-> Anchorhead -(121)-> NiJedha -(20)-> Kachirho -(66)-> Tipoca City -(141)-> Sundari -(437)-> Eriadu City -(101)-> Theed -(13)-> Otoh Gunga -(25)-> Coral City -(26)-> Stalgasin Hive -(317)-> Aldera -(751)-> Mos Eisley -(390)-> Cloud City
Total cost: 2843

real    0m0,008s
user    0m0,006s
sys     0m0,001s
```

## Technical Details

In this program, we define elements twice.
```c
#define MAX_CITIES 64
#define INF INT_MAX   
```
Firstly, the maximun number of cities that our program can afford (64 cities). Secondly, the maximun value that can a `integer` get. We can find the exact number of `INT_MAX` using the header file `limits.h`   

Now, before entering inside the fuction `main` we initialize some global variables. And we start with a `typedef` of a structure `struct`, because we want to create a new type of variable named `City` which will be a `struct` consisting of an array of 64 characters that will keep the name of a city.
```c
typedef struct {
    char name[256];  
} City;
``` 
Then, we create an array with the help of the `struct` `City` in order to keep the name of each city. At the same time, we make a two dimension array in which will stored the distance between two cities. We also initialize a `interger` variable `last_city` with the value `0` that keeps the number of cities stored in the array. That means the total number of different cities found in the file given. 
```c
City cities[MAX_CITIES];
int distance[MAX_CITIES][MAX_CITIES];
int last_city = 0;        
```

In addition, we have a fuction that finds the index of the current city.
```c
int city_index(char *name) {
    for (int i = 0; i < last_city; i++) {
        if (strcmp(cities[i].name, name) == 0) {
            return i; 
        }
    }
    return -1;
}
```
The fuction `city_index` return the index of the city given as an argument, so it returns an `integer`. For this implementation we use a `for` loop that run, looping through all the cities we have stored in the array of the cities' names. We start from the first city (cities[0].name) until the `last_city` read (cities[last_city].name). When we found that the name of the city given on the fuction is exactly the same as this one in the array (we can easily find this out with the fuction `strcmp`), the fuction `city_index` returns the index `i` from the `for` loop because is what we are looking for. If the index is not found, then the fuction returns `-1` as an failed indication.

Next fuction in the order is this one that add new cities in the `struct` `cities`. 

```c
int add_city(char *name) {
    if (last_city >= MAX_CITIES) {
        fprintf(stderr, "Error: Cannot add more cities. The limit of %d cities has been reached.\n", MAX_CITIES);
        return -1;
    }
    int index = city_index(name);
    if (index != -1) return index;
    strcpy(cities[last_city].name, name);
    return last_city++;
}
```
Firstly, the fuction accepts a pointer point a string named `name` which is the name of the new city we want to add. In the body of the fuction, in the beginning we check if we can add more cities. To be more specific, the number of `last_city` should not overcome `64`. If this condition is fauls, then the program prints a corresponding message, closes the file and return with exit code `1`. On the next step, with the help of the fuction `city_index` we check if the name of the city id stored in the array. If not then we return `-1` as usual to indicate the failure of the action. Now, if the name is new, then with the fuction `strcpy` we copy the name of the city (copy the string given) into the `cities[last_city].name`, or in other words inside the `struct` in the place where the name of the last city should be. Finaly, the fuction returns the new index of the array (the last index plus one) with the cities.

And at this point we should mention the most important fuction of this program. The fuction `find_best_route` which find the optimal route using a Greedy algorithm for the Traveling Salesman Problem (TSP). This algorithm always chooses the city with the least distance from the current city that has not yet been visited.
```c
void find_best_route(int *route, int *total_cost) {
    int visited[MAX_CITIES] = {0};
    *total_cost = 0;
    int current_city = 0;
    visited[current_city] = 1;  
    route[0] = current_city; 
    int counter = 1;  
    while (counter < last_city) {
        int min_cost = INF;
        int next_city = -1; 
        for (int i = 0; i < last_city; i++) {
            if (!visited[i] && distance[current_city][i] != -1 && distance[current_city][i] < min_cost) {
                min_cost = distance[current_city][i]; 
                next_city = i; 
            }
        }

        
        visited[next_city] = 1;  
        route[counter++] = next_city;  
        *total_cost += min_cost;  
        current_city = next_city;  
    }
}
```
Let's parse the fuction step by step. Firstly, we have the itializations. 
So, we create an array `visited[MAX_CITIES]` that keeps track of which cities have been visited. All cities are initially unvisitable (with a value of 0). Then we have the variable `*total_cost` that stores the total cost of the route. This variable is initialized to 0. Moreover, the variable `current_city` indicated the city we are currently visiting.  We always start from the city with index 0. After that, we mark city `0` as visited with this assignment `visited[current_city] = 1` and then we store city `0` at the beginning of the route `route[0] = current_city`. After,with the `counter` initialized to `1` we count how many cities we have visited, started from the city number `1`(city `0` is already visited). Now,we search for the optimal route. The function continues with a `while` loop that runs as long as there are unvisited cities `(counter < last_city)`. In order to find the city with the least cost, inside the first loop, we use another `for` loop `(int i = 0; i < last_city; i++)` to find the city with the least distance from the current city `(current_city)`, which is not visited yet. 
```c
if (!visited[i] && distance[current_city][i] != -1 && distance[current_city][i] < min_cost) {
    min_cost = distance[current_city][i];
    next_city = i;
}
```
In the above piece of code, this procedure selects the city with the least distance from the current city. For this city to be considered, it must not have been visited yet (i.e. `visited[i]` is `0`) and the distance between the two cities must be valid (i.e. different from `-1`). 
In the part that follows we update the current status. To be more specific, firstly for the visited city, as soon as we find the next city, we visit it and update the visited array:
```c
visited[next_city] = 1;
```
Secondly, we have to save the city to the route. So, we add this city to the route:
```c
route[counter++] = next_city;
```
Thirdly, we have to upgrade the total cost. So, we add the cost for the distance from the current city to the next one:
```c
*total_cost += min_cost;
```
Lastly, the updation of the current city. Especially, we update the current city for the next iteration of the loop:
```c
current_city = next_city;
```
About the completion, the loop continues until all cities are visited (that is, until `counter == last_city`), and the function terminates, having calculated the optimal route and total cost. The fuction is `void`, that's why we use pointers for the all the changes that we make and not `integer` variables for example, because we want all the change to be shown in the main program as well and not in the temporary copy of the fuction's variable in the stack.

Moreover, I should not forget to mention that Greedy Algorithm is simple and fast, but it does not guarantee finding the absolute optimal solution (i.e., the minimum possible cost for all cities). However, for small numbers of cities or situations where speed is more important than exact optimization, it can be very useful.

Another Limited point is that the algorithm always chooses the nearest city, but this may not always be the best choice for the overall route. For example, it may select a nearby city that will later cost more due to other choices.

However, I chose this method because I found it really easy to understand and to implement in no time without any fear or failure.

Now, let's talk about `main` fuction.

First of all, we check if the user is given the right arguments for the program to run properly.
```c
if (argc != 2) {
    fprintf(stderr, "Usage: ./jabbamaps <filename>\n");
    return 1;
}
```
If not the we print in the `stderr` the corresponding message.

Then, we open the file given with the following method:
```c
FILE *map_file = fopen(argv[1], "r");
    if (!map_file) {
        fprintf(stderr, "Failed to open file: %s\n", argv[1]);
        return 1;
    }
```
To be more precise, with the fuction `fopen` we open the given file with the parametre `"r"` that means `read`. In other words we want to read data from the file. So, we initialize a pointer of a `FILE` that controls the given file. If the file does not open properly (failed to open), then the program prints the corresponding message in the `stderr` and returns with exit code `1`. In order to print a message in the `stderr` we use the fuction `fprintf` which accepts 3 arguments. The first is the part of the output where the message is to be printed, the second is the message which we want to print in the screen and the third is the variables used in the part of the message and we want to print their value.

At this point, we should not forget to check if the file given is completely empty.
```c
if (fgetc(map_file) == EOF) {
        fprintf(stderr, "The file is empty\n");
        fclose(map_file);
        return 1;
    }
```
So, we use the fuction `fgetc` that accepts data from the file given as argument. This fuction, read the first character that is writen down in the text file. If this fuction failed to read the first character, then it returns `-1`. For this reason, we check if `(fgetc(map_file) == EOF)` and this condition is true then we print a corresponding message and we close the file.

In addition, because we want once more to read data from the start of the file given, we have to use another useful fuction, the fuction `rewind`.
```c
rewind(map_file);
```  
This function is used to move the file pointer back to the beginning of a file because later on we want to read data again from the file.

Then, we initialize the array of the distances with the value `-1`, so as to show that are still empty:
```c
 for (int i = 0; i < MAX_CITIES; i++) {
        for (int j = 0; j < MAX_CITIES; j++) {
            distance[i][j] = -1;
        }
    }
```
After that, we have to read the data from the file and stored them to the appropriate arrays.
```c
while (fscanf(map_file, "%255[^-]-%255[^:]: %d\n", name0, name1, &dist) == 3) {
    int city0_index = add_city(name0);
    int city1_index = add_city(name1);
    distance[city0_index][city1_index] = dist;
    distance[city1_index][city0_index] = dist;
}
```
So, we have a `while` loop that runs whenever the fuction `fscanf` read tree data from the file. The two first will be the names of two cities and the third one their distance between them. The format specifier `%255[^-]` means: "Read up to 255 characters, but stop when encountering a hyphen `(-)`". The `%255` is a width specifier, telling fscanf() to read up to 63 characters while `[^-]` is a character class. It means "any character except the hyphen (-)". The ^ inside the square brackets negates the class, indicating "all characters except the ones specified". 

After reading the data, we can also add an additional check for the distance given between the cities.
```c
if (dist >= MAX_DISTANCE) {
    fprintf(stderr, "Error: Distance between cities '%s' and '%s' exceeds the maximum allowed value of 2^31.\n", name0, name1);
    fclose(map_file);
    return 1;
}
```
`MAX_DISTANCE` is a define variable with the value 2<sup>31</sup>. If `dist` overcomes this limit then the program prints a corresponding message, closes the file and return with exit code `1`, that means that the program has failed to calculate the best roote.

Inside the loop, we add the two cities into the array of the cities's names (if they are not already stored) with the fuction `add_city` and at the same time we find their index (their order number in the array with the cities's names). We also add at the `distance` array their distance. All of these just we the read of the first line of the text file (we stop in the fisrt line because we have set the `fscanf` to stop after reading three elements). We add the distance twice because the array is two dymensions, so the distance between the `city0` and the `city1` is the same with the distance between the `city1` and the `city0`.

After reading all the data, we have to close the file:
```c
fclose(map_file);
```
And we continue calculating the best roote giving in the fuction `find_best_route` the array `route` for the store of the final roote and the memory address of the `total_cost` which is initialized to `0` as arguments.
```c
int route[MAX_CITIES];
int total_cost = 0;
find_best_route(route, &total_cost);
```
And lastly, we have to print the results we have found.
```c
printf("We will visit the cities in the following order:\n");
    for (int i = 0; i < last_city; i++) {
        printf("%s", cities[route[i]].name);
        if (i < last_city - 1) {
            int next_city = route[i + 1];
            int cost = distance[route[i]][next_city]; 
            printf(" -(%d)-> ", cost); 
        }
    }
    printf("\nTotal cost: %d\n", total_cost);
```
So, we run a `for` loop running through all the cities we have found  `(int i = 0; i < last_city; i++)` and we print the names of the cities in the same order as this on the array of `route`. Moreover, if the city is not the last one on the array `(i < last_city - 1)` we move to the next city on the `route` array `next_city = route[i + 1]` and we print the distance between the current and the next city `cost = distance[route[i]][next_city]`. After exiting the loop, we print the total cost of the route and we return `0`.