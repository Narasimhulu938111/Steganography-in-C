/*
Name: narasimhulu B
Roll no: 25026_270
Date: 16-12-2025
Project Title: Steganography
description:
Steganography hides data within a cover file (such as an image) by slightly modifying its bits, 
making the secret message invisible to the human eye.
*/


#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "decode.h"



//  ./a.out -e beautiful.bmp secret.txt [stego.bmp]
//  ./a.out -d stego.bmp [output.txt]
int main(int argc, char *argv[])
{
  if(argc < 2)
  {
    printf("Pass necessary arguments\n");
    printf("Hints: \n 1.Encoding : ./a.out  -e  <beautiful.bmp> <secret.txt> [<stego.bmp>]\n 2.Decoding : ./a.out <stego.bmp> <[output.txt]>\n");
    return e_failure;
  }

  if(check_operation_type(argv) == e_encode)//only checks which operation encoding or decoding
  {
    printf("Encoding option is choosed:\n");
    if(argc ==  2)
    {
      printf("Pass atleast 4 arguments\n");
      return e_failure;
    }
       if(argc == 3)
       {
        printf("Pass atleast 4 argumnets:\n");
        return e_failure;
       }
    EncodeInfo encode;
    if(read_and_validate_encode_args(argv, &encode)==e_success)
    {
      printf("Read and validated successfully :\n");
      printf("start encoding\n");
      if(do_encoding(&encode)== e_success)
      {
        printf(" encoding successful:\n");
        

      }
    }
    else
    {
      printf(" encoding not  successful:\n");
      return e_failure;
    }
    

  }
  else if( check_operation_type(argv) == e_decode)
  {
    printf("Decoding option is choosed:\n");
    if(argc ==  2)
    {
      printf("Pass atleast 4 arguments\n");
      return e_failure;
    }
      
    DecodeInfo decode;
    if(read_and_validate_decode_args(argv, &decode)==e_success)
    {
      printf("Read and validated successfully :\n");
       printf("start decoding\n");
       if(do_decoding(&decode)== e_success)
      {
        printf(" decoding successful:\n");
        

      }
      else{
        printf(" decoding not  successful:\n");
      return e_failure;

      }


    }
    else{
       printf("Read and validated failure:\n");
      return e_failure;

    }

    

   }
  else
  {
     printf("Provide either -e or -d\n");
     return e_failure;
  }


}

OperationType check_operation_type(char **argv)//checking here -e or -d for further process
{

  if(strcmp(argv[1],"-e")==e_success)
  {
    printf("Encoding is choosed correct:\n");
    return e_encode;
   
  }
  else if (strcmp(argv[1],"-d")==e_success)
  {
    printf("Decoding is choosed one:\n");
    return e_decode;
  }
  else
  {
    printf("Pass -e or -d as an arguments\n");
    return e_unsupported;
  }

}