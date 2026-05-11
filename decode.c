#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include "types.h"
#include "decode.h"


 Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
 {
    //./a.out -d stego.bmp (decode.txt)
   if(strstr(argv[2],".bmp")!=NULL)
   {
      decInfo->stego_image_fname=argv[2];
   }
   else{
    printf(".bmp is not present\n");
    return e_failure;
   }

   if(argv[3]!=NULL)
   {
      strtok(argv[3], ".");
      strcpy(decInfo->secret_fname,argv[3]);

   }
   else{
     strcpy(decInfo->secret_fname,"decode");
   }
   return e_success;

 }

 Status do_decoding(DecodeInfo *decInfo)
 {
      if(open_files_decode(decInfo)==e_success)
      {
        printf("Files open successfully:\n");
      }
      else{
        printf("Files not open successfully:\n");

        return e_failure;
      }

      printf("Enter the magic string:\n");
      scanf("%s",decInfo->magic_string);
      //printf("%s\n",decInfo->magic_string);
      char magic[50];
      if(decode_magic_string( magic, strlen(decInfo->magic_string),decInfo) ==e_success)
     {
        printf(" magic magic\n");
      }
      else
      {
        printf("Y u will laugh\n");
        return e_failure;
       }
      
        if(strcmp(magic,decInfo->magic_string)==0)//here we have to compare with encode na??
        {
          printf("Magic string decoded and matched:\n");
        }
        else{

            printf("Magic string not matched:\n");
            return e_failure;
        }

        // if(decode_exten_size(size, decInfo) ==e_success){

        // }

         if(decode_secret_file_extn( decInfo->fptr_stego_image,decInfo )==e_success)//this one
         {
            printf("Secret file extension decoding successful:\n");
         }
         else{
            printf("Secret file extension decoding not successful:\n");
            return e_failure;

         }
         if(decode_secret_file_data(decInfo) == e_success)
         {
          printf("Secret file data decoding successful:\n");

         }
         else{
          printf("Secret file data decoding not successful:\n");
          return e_failure;

         }
        
      return e_success;
 }

 Status open_files_decode(DecodeInfo *decInfo)
 {
      decInfo->fptr_stego_image= fopen( decInfo->stego_image_fname,"r");
      if(decInfo->fptr_stego_image==NULL)
      {
        perror("");
        return e_failure;
      }
      
       return e_success;
      
 }
  Status decode_magic_string(char * magic_string , int size,DecodeInfo *decInfo)//its already collected just pass magicstring
  {
    printf("Start decoding magic string:\n");

    fseek(decInfo->fptr_stego_image,54,SEEK_SET);

    if(decode_data_from_image(magic_string, size,decInfo)==e_success)
    {
        printf("Decode magic string successful:\n");
        magic_string[size] = '\0';
        printf("MG --> %s\n", magic_string);
       // printf("%s\n",magic_string);
    }
    else{
         printf("Decode magic string not successful:\n");
         return e_failure;
    }
     return e_success;

  }
  Status decode_data_from_image(char *data, int size, DecodeInfo *decInfo)
  {
      char buffer[8];
      //printf("%lu\n",ftell(decInfo->fptr_stego_image));
      //printf("%d\n",size);
      for(int i=0;i<size;i++)
      {
        fread(buffer,8,1,decInfo->fptr_stego_image);
         data[i]= decode_byte_from_lsb( buffer);
      }
      printf("Decoded data from image file:\n");
      return e_success;
  }

   char decode_byte_from_lsb( char *image_buffer)
   {
       char data=0;
       for(int i=0;i<8;i++)
       {
         data = data | ((image_buffer[i] & 1) << i);


       }
       //printf("%c\n",data);
       
       return data;
       
   }

  

 Status decode_secret_file_extn( FILE*file_extn,DecodeInfo *decInfo )
 {
    
    int extension=decode_exten_size(decInfo->fptr_stego_image, decInfo);
    
    // char extn[extension+1];//invluding '\0' character->.txt
    decode_data_from_image(decInfo->secret_file_extn, extension , decInfo);
  

    decInfo->secret_file_extn[extension]='\0';
    //printf("%s\n",extn);
    // strcpy(decInfo->secret_file_extn , extn);

    strcat(decInfo->secret_fname, decInfo->secret_file_extn);
    decInfo->fptr_secret = fopen( decInfo->secret_fname,"w");
    printf("Secret Fname -> %s\n", decInfo->secret_fname);

    return e_success;



 }



  int decode_exten_size(FILE *file_extn, DecodeInfo *decInfo )
   {
      int size;
      size=decode_size_from_lsb(file_extn);
      return size;

   }
   int decode_size_from_lsb(FILE *file_extn)//generic function for integers
   {
       char buffer[32];
       //printf("%lu\n",ftell(file_extn));
       fread(buffer , 32 , 1 ,file_extn);
       int size=0;
       for(int i=0;i<32;i++)
       {
        
        size = size | ((buffer[i] & 1) << i);
       }
       //printf("%lu\n",ftell(file_extn));
       //printf("%d\n",size);
       return size;




   }
   Status decode_secret_file_data(DecodeInfo *decInfo)
   {
     int size = decode_size_from_lsb(decInfo->fptr_stego_image);
     
      char *buffer = (char *)malloc(size);
      if(buffer == NULL)
      {
        printf("Memory no \n");
        return e_failure;
      }
      
      decode_data_from_image(buffer, size, decInfo);
      FILE *fptr = fopen(decInfo->secret_fname, "w");
      if(fptr == NULL)
      {
        perror("");
        free(buffer);
        return e_failure;
      }
      fwrite(buffer,size,1,fptr);
      fclose(fptr);
      free(buffer);
      return e_success;

   }