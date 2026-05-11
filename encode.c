#include "types.h"
#include "encode.h"

#include <stdio.h>
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
     
       if(strstr(argv[2],".bmp") != e_success)
      {
        printf(".bmp file is there:\n");
        encInfo->src_image_fname = argv[2];

        
      }
      else
      {
        printf("Please upload bmp file:\n");
        return e_failure;
      }
      if(strstr(argv[3],".")!=e_success)
      {
        printf(".txt file is there:\n");
        encInfo->secret_fname=argv[3];
        strcpy(encInfo->extn_secret_file, strstr(argv[3],"."));
        //printf("1. hii\n");
        
      }
      else
      {
        printf("Upload .txt file okk\n");
        return e_failure;
      }
   
     if(argv[4]!=NULL)
     {
      if(strstr(argv[4],".bmp")!=e_success)
      {
        printf("Output is there:");
        encInfo->stego_image_fname=argv[4];
         
      }
    }
    else
      {
        //printf("hii\n");
        encInfo->stego_image_fname="stego.bmp";
        //printf("hello\n");
      }
      return e_success;
    }
 
Status open_files(EncodeInfo *encInfo)
{
       encInfo->fptr_src_image = fopen(encInfo->src_image_fname,"r");//function defination open beautiful.bmp in read mode
      
        if(encInfo->fptr_src_image!=NULL)
        {
          printf("Source file is present:\n");
          
        }
        else
        {
          printf("Source file is not  present:\n");

          return e_failure;
        }
      encInfo->fptr_secret=fopen(encInfo->secret_fname,"r");//open  secret.txt in read mode
      if(encInfo->fptr_secret!=NULL)
        {
          printf("Secret file is present:\n");
          
        }
        else
        {
          printf("Secret file is not present:\n");

          return e_failure;
        }
          encInfo->fptr_stego_image=fopen(encInfo->stego_image_fname,"w");// open stego.bmp in write mode
        {
         
          printf("Stego file is present:\n");
        }
        return e_success;


 }


 Status do_encoding(EncodeInfo *encInfo)
 {
   if(open_files(encInfo)==e_success)//function call//think once
   {
    printf("Files are opened:\n");
   }
   else{
     
    return e_failure;

   }

   if(check_capacity(encInfo)==e_success)
   {
    printf("I have checked capacity\n");
   }
   else
   {
    printf("Low caopacity\n");
    return e_failure;
   }

   if(copy_bmp_header(encInfo)==e_success)
   {
    printf("Copoied header bytes\n");
   }
   else{
    printf("Not copied header\n");
    return e_failure;
   }

   printf("Enter the string:\n");
   scanf(" %[^\n]",encInfo->magic_string);
   int len=strlen(encInfo->magic_string);
   if(encode_magic_string(encInfo->magic_string, len, encInfo)==e_success)
   {
    printf("magic string is successfully:\n");
   }
   else{
    printf("magic string is not successfully:\n");
     return e_failure;

   }
   
   printf("%s\n",encInfo->secret_fname);
    //strcpy(encInfo->extn_secret_file,strchr(encInfo->secret_fname,'.'));//here I need to collect using pointer na
    // char *p=strchr(encInfo->secret_fname,46);
    // if(p!=NULL)
    // {
    //   strcpy(encInfo->extn_secret_file,p);
    // }
    // else{
    //   printf("Go and sleep:\n");
    // }
   
    printf("%s\n",encInfo->extn_secret_file);
   printf("2\n");
   if(encode_exten_size(strlen(encInfo->extn_secret_file),encInfo) == e_success)
   {
      printf("Extention size encoded successfully\n");
   }
   else{
     printf("Extention size encoded not successfully\n");
      return e_failure;

   }

   if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo)==e_success)// encode .txt
   {
    printf("Successs\n");
   }
   else{
    printf("Not successful:\n");
     return e_failure;
   }

   if( encode_secret_file_size(encInfo->size_secret_file,encInfo)==e_success)
   {
    printf("Secret file size encoded successfully:\n");
   }
   else{
    printf("Secret file size encoded not successfully:\n");
     return e_failure;

   }
   if(encode_secret_file_data(encInfo)==e_success)
   {
    printf("SEcret File data encoded:\n ");
   }
   else{
     printf("SEcret File data not encoded:\n ");
      return e_failure;

   }


   if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_success)
   {
    printf("Remaining data encoded:\n ");
   }
   else{
     printf("Remaining data not encoded:\n ");
     return e_failure;
   }



   





  return e_success;
   
}

Status encode_exten_size(int size,  EncodeInfo *encInfo)
{
   //char buffer[32];
    
  //fread(buffer,32,1, encInfo->fptr_src_image);

  encode_size_to_lsb(size,encInfo);// like buffer how to passs

 // fwrite(buffer,32,1, encInfo->fptr_stego_image);
   return e_success;


}

Status check_capacity(EncodeInfo *encInfo)
{
  
   
   encInfo->image_capacity = get_image_size_for_bmp(encInfo -> fptr_src_image);//find source.bmp size

    printf("Got the image size:\n");
   
  encInfo->size_secret_file = get_file_size(encInfo -> fptr_secret);//find secret.txt size

    printf("Got the secret file size:\n");

    if(encInfo->image_capacity > 16 + 32 + 32 + 32 + encInfo->size_secret_file*8)
    {
      return e_success;
    }
    else
    {
      return e_failure;
    }
   
}

uint get_image_size_for_bmp(FILE *fptr_image)
{
  uint width,height;
  fseek(fptr_image,18,SEEK_SET);//skip 18 bytes 
 // printf("%lu\n", ftell(fptr_image));
  fread(&width,4,1,fptr_image);
 // printf("%lu\n", ftell(fptr_image));
  fread(&height,4,1,fptr_image);
 // printf("%lu\n", ftell(fptr_image));
  rewind(fptr_image);
 // printf("%lu\n", ftell(fptr_image));
  
  return width * height * 3;

}

uint get_file_size(FILE *fptr)
{
  fseek(fptr,0,SEEK_END);
  return ftell(fptr);
}

Status copy_bmp_header(EncodeInfo *encInfo)
{
  char buffer[54];//copy first 54 bytes of header from beautiful.bmp to stego.bmp

  fread(buffer,54,1, encInfo->fptr_src_image);
  fwrite(buffer,54,1, encInfo->fptr_stego_image);
  return e_success;
}
   

Status encode_magic_string (char *data,int size, EncodeInfo * encInfo)
{


  if(encode_data_to_image(data, size,encInfo)==e_success)
  {
    printf("Encoded magic string successful:\n");
  }
  else{
    printf("Encoded magic string not  successful:\n");
  }
      //sending magic string,and sizeof magic string and structure address

      //strcpy(encInfo->extn_secret_file,strchr(encInfo->secret_fname,'.'));
  return e_success;

}

Status encode_data_to_image(char *data, int size,EncodeInfo *encInfo)//this is the generic function.1.#*,2..txt 3.data will be stored
{
   //8 bytes because for encoding any file
  for(int i = 0; i < size; i++)
  {
    fread(encInfo->image_data, 8,1,encInfo->fptr_src_image);//to encode #
    encode_byte_to_lsb(data[i], encInfo->image_data); // # and that geted 8 bytes//image->data -8 bytes of that
    fwrite(encInfo->image_data,8,1,encInfo->fptr_stego_image);
  }

  return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
  //logic

  for(int i=0;i<8;i++)
  {
     int get=(data>>i)&1;
     int clear=image_buffer[i] & 0xFE;
     image_buffer[i]=get | clear;
    
    
  }
  return e_success;
 
}


Status encode_size_to_lsb(int size,EncodeInfo *encInfo)//generic function for integers
{
  char buffer[32];//size is integer so 32 bits
  fread(buffer,32,1,encInfo->fptr_src_image);
  for(int i=0;i<32;i++)
  {
     int get = ((size >> i) & 1);
     int clear = (buffer[i]  & 0xFE);
     buffer[i] = get | clear;
  }
   
  fwrite(buffer,32,1,encInfo->fptr_stego_image);
  return e_success;

}
Status encode_secret_file_extn(char *file_extn, EncodeInfo *encInfo)//for encoding characters use the generic function
{
   printf("------>%s<--------\n",encInfo->extn_secret_file);
  encode_data_to_image(file_extn, strlen(file_extn),encInfo);
  return e_success;
  

}
 Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
   encode_size_to_lsb(file_size,encInfo);//(size,structure)
   return e_success;

}
Status encode_secret_file_data(EncodeInfo *encInfo)
{
  char str[encInfo->size_secret_file];
  fseek(encInfo->fptr_secret,0,SEEK_SET);
  fread(str,encInfo->size_secret_file,1,encInfo->fptr_secret);
  encode_data_to_image(str,encInfo->size_secret_file,encInfo);
  return e_success;
  
}
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
  char ch;
  while(fread(&ch,1,1,fptr_src)>0)
  {
    fwrite(&ch,1,1,fptr_dest);
  }
  return e_success;
}