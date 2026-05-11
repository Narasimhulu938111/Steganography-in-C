#ifndef DECODE_H
#define DECODE_H

#include "types.h"

typedef struct Decode_Info
{
    //for stego image 
    char *stego_image_fname;//to store file name
    FILE *fptr_stego_image;//file pointer


    //for secret file
    char secret_fname[20];
    FILE*fptr_secret;
    char secret_file_extn[30];

    //for magic string

    char magic_string[100];

    
}DecodeInfo;

OperationType check_operation_type(char **argv);

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

Status open_files_decode(DecodeInfo *decInfo);

 Status do_decoding(DecodeInfo *decInfo);

 Status  decode_magic_string(char * magic_string , int size,DecodeInfo *decInfo);

Status decode_data_from_image(char *data, int size,DecodeInfo *decInfo);

 char decode_byte_from_lsb(char *image_buffer);

 int decode_exten_size(FILE *file_extn, DecodeInfo *decInfo );


int decode_size_from_lsb(FILE *file_extn);

 Status decode_secret_file_extn( FILE *file_extn,DecodeInfo *decInfo );

Status decode_secret_file_data(DecodeInfo *decInfo);


#endif