# Playing with the cmdline

## Table of Contents
- [Description](#description)
- [byte0](#byte0)
- [byte1](#byte1)
- [byte2](#byte2)
- [byte3](#byte3)
- [byte4](#byte4)
- [byte5](#byte5)
- [byte6](#byte6)
- [byte7 Part One](#byte7-part-one)
- [byte7 Part Two](#byte7-part-two)
- [byte8](#byte8)
- [byte9](#byte9)
- [byte10](#byte10)
- [byte11](#byte11)


## Description

In this exercise we use the command line of Linux, doing SSH
on remote servers and solving problems with console commands. We enter IP address `52.86.144.139` via terminal and we recover
specific information. There are 12 different users (byte0-byte11) that
correspond to 12 different problems/sub-questions. For all users
the code to enter is `bits&bytes`. In each subquery we search
a string that can be a single word or multiple words separated by
underscore character `_` - for example: `something_like_that`.

You can easily find the content of `solution.txt` file by simple run the command:
```ssh
cat solution.txt
```
Something like that will appear on your screen:
```ssh
byte0: ...
byte1: ...
byte2: ...
...
byte11: ...
```
(the tree dots `...` represent a specific code)


## byte0

Starting the journey!

First day:

I decided to enter into byte0 computer. The experience was totally fun!
Firstly, I ran in my terminal this command: 
```ssh
ssh byte0@52.86.144.139
```
in order to have access in byte0's folders. Then I run the command: 
```ssh
ls
```
I realize that there was a file name `xx_xx_xx_xx`. I changed directory 
with the command: 
```ssh
cd
```
 and then the name of the folder. After that 
I ran again the command: 
```ssh
ls
```
and I fund out that there was another 
folder. I changed directory again and I continue the same process again 
and again... After some minutes, in the final folder there was a file 
named `treasure`. So, I desided to ran the command: 
```ssh
cat treasure
```
 so 
as to see what was written inside the file `treasure`. I fund this text: 
```ssh
You made it this far! Challenge complete! Congratulations!

Your secret code is: now_you_know_how_to_change_directories",
```
I copied the secret code and I pasted it into the `solution.txt`.
So, basically that was mostly the process I used in order to find a 
solution and lastly found the secret code. (To be honest I didn't use the `tab` for the autocomplete although it was mentioned in the instructions. As a result, I spent a lot of time writing again and again the full name of each folder.)

## byte1
    
Second day:

Part 1:

I ran the command 
```ssh
exit
```
 and I left from byte0's computer. Then, I 
ran this command: 
```ssh
ssh byte1@52.86.144.139
```
 and I entered inside byte1's 
computer. So as to discover what command 
```ssh
supercalifragilisticexpialidocious
```
do I ran 
```ssh
man supercalifragilisticexpialidocious
```
This text was written down:
```ssh
"SUPERCALIFRAGILISTICEXPIALIDOCIOUS(1)                                                      User Commands                                                      SUPERCALIFRAGILISTICEXPIALIDOCIOUS(1)

NAME
       supercalifragilisticexpialidocious - even though the sound of it may sound quite atrocious!

SYNOPSIS
       supercalifragilisticexpialidocious

DESCRIPTION
       This is a fake command that serves no real purpose other than to teach about using the `man` command.

       If you made it this far, congratulations! Here's the code you were looking for:

            in_every_job_that_must_be_done_there_is_an_element_of_fun

OPTIONS
       None. This command is just for fun.

AUTHOR
       Barry Poppins (Copyright 2024).

supercalifragilisticexpialidocious v1.0
```

I copied the code and then I pasted in the `solution.txt` file. After that
I left again with the command 
```ssh
exit
```
## byte2 

Second day:

Part 2:

With the same process as before I entered byte2's computer. The first command 
I ran was 
```ssh
ls
```
in order to check the files and folders. Then, I fund that there
was a file named `shakespeare.txt`. I followed the instructions and I ran the 
command 
```ssh
grep "will find" shakespeare.txt
```
and not simply 
```ssh
cat shakespeare.txt
```
I realized that this command not only appears the inside of the text file but also
marked the phrase that was inside quotation marks. Very practical if you searching
for something specific. This text was appeared:
```ssh
He that sweetest rose will find
    That draw his knives i' th' war. Well, I will find him;
    If circumstances lead me, I will find
    But I will find him when he lies asleep,
    The Cardinal instantly will find employment,
    In time will find their fit rewards. That seal
    Cranmer will find a friend will not shrink from him.
    If you do love me, you will find me out.
    I will find you twenty lascivious turtles ere one chaste
  FORD.  [Aside]  I will be patient; I will find out this.
  THESEUS. She will find him by starlight. Here she comes; and her
    when she is sated with his body, she will find the error of her
    required conveniences, her delicate tenderness will find itself
    Post you to London, and you will find it so;
No one will find this: grep_is_your_friend
  Fellow. I have a head, sir, that will find out logs
    Can couch for fear but I will find them out;
    will breed no terror in the youth: he will find it comes from a
    The crown will find an heir. Great Alexander
```  
Then, I copied the code and I pasted it in the `solution.txt` file.

## byte3

Second day:

Part 3:

I continued with the next one, the byte3. After entered in the computer
I ran the command 
```ssh
ls
```
so as to make sure what it was inside. I fund out 
that there were two files. One: `shakespeare.modified.txt`, Two: `shakespeare.txt`.
Then, I try to use the command 
```ssh
diff
```
Although, I didn't know how to use this 
command, so I ran this command 
```ssh
man diff
```
I fund an almost complete guide how
to use it. I closed it and I ran the command 
```ssh
diff shakespeare.modified.txt shakespeare.txt
```
Then this was writen in my screen: 
```ssh
11542c11542
<     And all the men and women merely programmers;
---
>     And all the men and women merely players;
```

So, the difference was the word `programmers` in the modified file.
I supposed that this was the secret word that's why I copied and pasted in
the file `solution.txt`. These were I believe all the steps I followed.

## byte4

Third day:

Part 1:

First of all, I ran the usual command 
```ssh
ssh byte4@52.86.144.139
```
I entered
byte4's computer, a computer full of folders and files. I found this out because
I ran the commant 
```ssh
ls
```
and I saw a folder named 
`maze`. Inside this folder were
other folders named `left`, `right` and even `center`. In each one of these there
were others as well with the same names and after some digging, I found folders
with the names "1" until "8" respectively. This was chaotic that's why I decided
to use the command 
```ssh
find
```
So, I ran the command: 
```ssh
find / -name "cup.txt" 2>/dev/null
```
Firstly, I ran the command: 
```ssh
find / -name "cup.txt" 
```
but a lot of commands covered the
screen with the message: 
```ssh
Permission denied
```
Finally, a filepath appeared, the next one:
```ssh
/home/byte4/maze/left/right/8/cup.txt
```
With the help of the command 
```ssh
cd
```
I changed directoried gradually and I reached my destination.
When I was there: 
```ssh
/home/byte4/maze/left/right/8/
```
I ran the command 
```ssh
cat cup.txt
```
in order
to see what was writen in the file. I found this message: 
```ssh
you_just_found_the_triwizard_cup
```
my secret code. I copied it and I pasted in the usual `solution.txt` file.  

## byte5

Third day:

Part 2:

With the same process as before I entered byte5's computer. The first command I run was 
```ssh
ls
```
and the only file there was the `byte5.c`. I also ran the command 
```ssh
pwd
```
in order to see 
where I was. I was in the filepath 
```ssh
/home/byte5
```
Then I tried to compile the file `byte5.c` 
but this message appeared: 
```ssh
/usr/bin/ld: cannot open output file byte5: Permission denied
collect2: error: ld returned 1 exit status
```
So, I tried to find another solution. I tried
to created a new folder with the name `tmp`, athough without any efford again 'cause 
```ssh
Permission denied
```
After that I tried to copy the file into a new folder without even 
created before. This one failed once more. More specifically I ran the command: 
```ssh
cp byte5.c tmp
```
My next step was to create a directory named `default` inside another one 
named `tmp`. This command was successful. This one: 
```ssh
mkdir /tmp/default
```
Then, I moved 
in this filepath and I try to copy over there the file `byte5.c` as the instructions 
mentioned. Fisrt I tried this: 
```ssh
cp byte5.c .
```
but nothings happend because it couldn't
find any file with the same name. I returned in the home folder with the command 
```ssh
cd
```
Then,
I ran this command: 
```ssh
cp byte5.c /tmp/default
```
in order to copy the file in the new folder.
After that I moved over there with the command 
```ssh
cd
```
and in this spot I compiled the file.
I ran the command 
```ssh
gcc -o byte5 byte5.c
```
and then this one 
```ssh
./byte5
```
so as to run the 
program. This appeared in my screen: 
```ssh
Usage: ./byte5 <SDI>
```
I tried to understand what
was supposed to do. I renamed the programm, compiled it again and finaly ran it again
but nothings changed. I also run the command 
```ssh
pico byte5.c
```
in order to see what was 
writen in the fisrt place. I realized that I should find the next step if I wanted to 
get the secret word. So, after running once more the program I texted 
```ssh
./byte5 sdi2400159
```
(my sdi) and lastly the key was there: 
```ssh
Here is your key: sdi2400159_1729192224_-1759960352_195_134_65_85_35410_22
```
Very happy to find it after a lot time of searching and trying ulternative methods. Then, 
the usual process happend with the copy and paste. 

## byte6

Forth day:

Part 1:

I was before in byte6's computer. I ran the command 
```ssh
ls
```
to see what was inside. I found 
only a `.zip` file named `byte6.zip`. I make a lot of efford in order to achieve to unzip
the specific file. I ran different commands like 
```ssh
unzip byte6.zip
```
or 
```ssh
unzip -l byte6.zip
```
or 
```ssh
unzip -q byte6.zip
```
or other different versions with more letters and words. Unfortunately,
nothing happened. Just the message:
 ```ssh
error:  cannot create byte6.txt
        Permission denied
```        
After some minutes I ran the command: 
```ssh
unzip -p byte6.zip
```
and for my good shake I found this 
message: 
```ssh
unzipping_was_never_so_easy
```
my secret password. 

To be more detailed, `-p` is an option that stands for "pipe." It tells `unzip` to send the contents of the .zip file to the standard output (stdout) instead of extracting them to a directory. Essentially, the command will display the contents of the `.zip` file directly to the terminal without creating any files on disk. So, the command: 
```ssh
unzip -p byte6.zip
```
will read the contents of the byte6.zip archive and display them to the terminal. And my final step, I did the usual process with
the copy and paste.

## byte7 Part One

Forth day:

Part 2:

Long investigation and research but finally nothing in the surface. I ran every command I could
inside byte7's computer but without any use. The same and the same command appeared every time
(or almost the same)
```ssh
byte7.txt
tar: byte7.txt: Cannot open: Permission denied
tar: Exiting with failure status due to previous errors
```
Sorry, but I give up. Maybe, I will try later or another day.
(In the end of this file you will find the answear for byte7).

## byte8

Forth day:

Part 3:

This one was one of the easiest. I entered byte8's computer and the fisrt command I ran was 
```ssh
ls
```
Then, because the command 
```ssh
cat
```
didn't work, I tried the command: 
```ssh
pico carriage_return.txt
```
I entered the environment of NANO and I found the next text writen down:
```ssh
��� no_more_secrets_from_you
There is absolutely nothing to see here. Move along.
```
There was my secret word. I copied and pasted it in the solution.txt file.

## byte9

Forth day:

Part 4:

This time I was inside byte9's computer. I ran the command 
```ssh
ls
```
 The result was 
 ```ssh
 -
 ``` 
Then I ran the command 
```ssh
cd -
```
A message appeared that it couldn't find any file or directory
with this name. I ran th command 
```ssh
cd ..
```
There in the direcroty
```ssh
 /home/
 ```
 I ran the command
```ssh
cd byte9/-
```
Nothing again. Then, I ran the command 
```ssh
cd
```
Then, I ran the command 
```ssh
cd /home/byte9/-
```
and this message appeared: 
```ssh
/home/byte9/-: line 1: filepaths_can_be_useful: command not found
```
Perfect, I found my code. And the next step was the copy and paste as usual.

## byte10

Fifth Day:

Part 1:

I entered with the same way inside byte10's computer. The first command I ran was 
```ssh
ls
```
I found this
line writen: 
```ssh
i_wonder_what_this_does names.txt
```
As I realized, I have already found the code (this was a first impression, but in the end it was proved that this code was not the correct one because I was actually searching for name as my code), although
I tried to use the commands 
```ssh
sort
```
 and 
 ```ssh
 head
 ```
 in order to see what they are actually doing. I found out
that the command 
```ssh
sort
```
print the content of the file `names.txt` in alphabetic order. On the other hand,
the command 
```ssh
head
```
print only the ten first lines of the content of the file. By the way, the tenth name on 
the order (alphabetic) was `Adorne`. You can easily find it if ran the command 
```ssh
sort names.txt
```
and then 
count till the tenth name or first ran the command 
```ssh
sort names.txt
```
then copy the content appeared on the 
screen. After, ran the command 
```ssh
pico names.txt
```
paste the content you have already copied in the file
but firstly delede the previous content (in other words we want to replace the content). Save the file,
close it and then ran again the command 
```ssh
head names.txt
```
Now you will fine the name that you are searching
on the bottom line. That's it! [Sorry, I'm back again. Before some moments I wrote the above description
I realize that I could also have writen this command to solve my problem easily and faster:
```ssh
sort name.txt | head
```
using pipe.]

## byte11

Fifth day:

Part 2:

Finally, the last code. Let's start describing. After I ran the usual command 
```ssh
ssh byte11@52.86.144.139
```
and 
then the code 
```ssh
bits&bytes
```
I had access to byte11's computer. I ran the command 
```ssh
ls
```
I found only the 
file `births.txt`. I ran the command 
```ssh
cat births.txt
```
in order to see what was inside. Actually a lot
of names, some unique, some same as others. So, the next command I ran was 
```ssh
sort births.txt
```
but without 
any use because there was again plenty of names without knowing the exact number of each one. That's why
I tried the command 
```ssh
uniq
```
but in combination with the previous one. I tried a lot versions but the one
that was more convenient was this one: 
```ssh
sort births.txt | uniq -c | sort -nr | head
```
So, in othe words
I sorted the names alphabetically, then I removed the duplicated lines and I wrote in numbers how often the 
specific name appears, I sorted again but this time based on numbers and not letter on the wane. Finally
these beautiful lines appeared: 
```ssh
      9 Kelley
      8 Mira
      8 Eugine
      8 Eleanora
      8 Dredi
      8 Domini
      8 Caryl
      8 Alikee
      7 Zara
      7 Valentina    
```
The missing code was "Kelley".

## byte7 Part Two

Fifth day:

Part 3:

Back to byte7! After some more tries and more time spending in front of the screen typing simular commands
with 
```ssh
tar -
```
I found the correct one! So, this one was the right one: 
```ssh
tar -xzvf byte7.tar.gz --to-stdout
```
and this message appeared: 
```ssh
byte7.txt
tar_jokes_dont_stick
```
The secret code!!!FINALLY! And before ending a small description of the above command. The command: 
```ssh
tar -xzvf byte7.tar.gz --to-stdout
```
performs the following actions:

* `tar`: This is the command used to create, extract, or manipulate `.tar` archives in Linux.
* `-x`: This option tells `tar` to extract the contents of an archive.

* `-z`: This option tells `tar` to decompress the archive using gzip (it’s typically used for `.tar.gz` or `.tgz files`).

* `-v`: This option stands for verbose. It tells `tar` to list the files it is extracting (i.e., show the names of the files as they are extracted).

* `-f`: This option specifies the file to operate on. The file `byte7.tar.gz` is the archive to be extracted.

* `byte7.tar.gz`: This is the name of the `.tar.gz` archive you want to extract.

* `--to-stdout`: This option directs `tar` to send the extracted contents to the standard output (stdout), i.e., the terminal, instead of extracting the files to disk.

In other words, the above command will first decompress the `byte7.tar.gz` file using gzip, then extract its contents and then instead of extracting the files to the current directory, the extracted content is sent to stdout, meaning it will be displayed directly in the terminal (unless you redirect it elsewhere).
