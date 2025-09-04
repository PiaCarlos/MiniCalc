#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

// I took the code in the website scaler by the author Eshaan Gupta : https://www.scaler.com/topics/gcd-of-two-numbers-in-c/ 

int gcd (int a, int b) {
	int i = 0, min_num = a, gcd = 1;
	if (a == 0) {
		return b;
	} else if (b == 0) {
		return a;
	}
	while (a != b) {
		if (a > b)
			a = a - b;
		else 
			b = b - a;
	}
	return a;
}

// will convert the arguments given by the user in long intergers, gives an error if not possible. 
long convert_long_int(const char *string) {
    char *endPoint;
    long num = strtol(string, &endPoint, 10);
    if (*endPoint != '\0') {
        fprintf(stderr, "Error: one of the number(s) given by the user is not a valid input \n");
        exit(4);
    }
    return num;
}


double convert_double(const char *string) {
    char *endPoint;  
    double num = strtod(string, &endPoint);
    if (*endPoint != '\0') {
        fprintf(stderr, "Error: one of the number(s) given by the user is not a valid input \n");
        exit(4);
    }
    return num;
}


int main(int argc, char *argv[]) {

    // Check if it has at least one argument
    if (argc < 2) {
        fprintf(stderr, "Error: Minicalc requires at least one command-line argument\n");
        return 1;
    }

    // Check if the first argument is one of the valid ones. 
    if (strcmp(argv[1], "+") != 0 && strcmp(argv[1], "gcd") != 0 
        && strcmp(argv[1], "sqrt") != 0 && strcmp(argv[1], "anagram") != 0) {

        fprintf(stderr, "Error: The first command-line argument must specify one of the allowed operations\n");
	return 2; 
    }

// Configuration of addition operator 
   if (strcmp(argv[1], "+") == 0){
       // Check if it has the correct number of arguments after the addition sign
       if (argc != 4){
          fprintf(stderr, "Error: the number of subsequent command-line arguments must be 2, num1 and num2\n");
	  return 3;
       }
	
       // Convert the arguments to long intergers, if they aren't the correct type, it gives an error
        long num1 = convert_long_int(argv[2]);
        long num2 = convert_long_int(argv[3]);
     

      long addition = num1 + num2;
      printf("%ld\n", addition);
      return 0;
   }


// Configuration of gcd operator
   if (strcmp(argv[1], "gcd") == 0){
    // Check if it has the correct number of arguments after the gcd operation
       if (argc < 4){
          fprintf(stderr, "Error: the number of subsequent command-line arguments must be at least 2, num1 and num2\n");
	  return 3;
       }

   // Check if all imputs of the GCD operation are bigger than 0
       for (int i = 2; i < argc; i++) {
            if (convert_long_int(argv[i]) <= 0) {
                fprintf(stderr, "Error: All inputs of the GCD operation must be positive integers\n");
                return 7;
   	    } 
       }

  long result = convert_long_int(argv[2]);

 
  // A for loop that interates over all the numbers given by the user. 	
  for (int i = 3; i < argc; i++){
  
/* 
This works because the initial result is the GCD of the first two parameters. The result 
changes based on the following numbers. At start, the outcome is the gcd of the two initial numbers.
The result becomes the gcd of the initial result with the third parameter, and so on, until it is the gcd of all numbers.
*/

  result = gcd(result, convert_long_int(argv[i]));

  }

  printf("%ld\n", result);
  return 0; 

  }

// Configuration of sqrt operator
   if (strcmp(argv[1], "sqrt") == 0){                                                                                         
     // Check if it has the correct number of arguments after the sqrt operation             
     if (argc != 3){
        fprintf(stderr, "Error: the number of subsequent command-line arguments must be 1\n");
        return 3;
     }
     
   double num = convert_double(argv[2]);
   // Check if the num given by the user is greater than zero, if not, it gives an error 
   if (num < 0) {
      fprintf(stderr, "Error: the number given by the user should be a positive number\n");
      return 5;
   }

   double result = sqrt(num);
   printf("%f\n", result);
   return 0;

   }


// Configuration of anagram operator 
  if (strcmp(argv[1], "anagram") == 0){    
     // Check if it has the correct number of arguments after the sqrt operation
     if (argc != 4){
        fprintf(stderr, "Error: the number of subsequent command-line arguments must be 2, string1 and string2\n");
        return 3;
     }
     
     // Check if both strings are only composed of lowercase letters, if not, it gives an error
     for (int i = 2; i < argc; i++) {
	  char *ch = argv[i];
          while(*ch){
	      if (*ch < 'a' || *ch > 'z'){
	          fprintf(stderr, "Error: the strings given by the user must consist only of lowercase letters\n");
	          return 6;
	      }
	      ch++;
	  }
     }	  

    int str1_len = strlen(argv[2]);
    int str2_len = strlen(argv[3]); 
    
    // If the strings don't have the same size, they can't be anagrams of each other.
    if (str1_len != str2_len) {
	printf("false\n");    
	return 0;
    }

    int i = 0;
    int n = 0;

    // firstly, we will create an array counter
    int counter[256] = {0};
    // then, we will add occurences from str1 and subtract occurrences from str2
        while(i < str1_len) {
            counter[(int)argv[2][i]] += 1 ;
            counter[(int)argv[3][i]] -= 1;
	    i += 1;
        }

    // If counter is full of zeros, then all characters are in both strings and they have the same size, so an anagram
    
    while(n < 256) {
       if(counter[n] != 0) {
          printf("false\n");
          return 0;
       }
       n += 1;
    }

    printf("true\n");
    return 0;
       
   }

 }


