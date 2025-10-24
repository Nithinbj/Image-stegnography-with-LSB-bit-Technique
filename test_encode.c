#include <stdio.h>
#include "decode.h"
#include "encode.h"
#include "types.h"
#include<string.h>
OperationType check_operation_type(char *argv[])
{
    {
        if(strcmp(argv[1],"-e")==0)
        {
            return e_encode ;
        }
        else if(strcmp(argv[1],"-d")==0)
        {
            return e_decode ; 
        }
        else
        {
           return e_unsupported ;
        }
    }
  }

int main(int argc ,char*argv[])
{
    if(check_operation_type(argv) == e_encode)
    {
      printf("----------you have choosed encoding----------\n");
      EncodeInfo encInfo;
        if(read_and_validate_encode_args(argv,&encInfo)==e_success)
        {
         printf("Read and validate is sucess\n");
          if(do_encoding(&encInfo)==e_success)
          {
            printf("encoding sucessfull\n");
          }
        }
        else
        {
         printf("read and validaiate unsucessfull\n");
         return e_failure;
        }
    }
   else  if(check_operation_type(argv) == e_decode)
    {
        printf("you have choosed decoding\n");
        DecodeInfo decInfo;
        if(read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            printf("Read and validate is success\n");
            if(do_decoding(&decInfo) == e_success)
            {
                printf("Decoding successful\n");
            }
            else
            {
                printf("Error: Decoding failed\n");
                return e_failure;
            }
        }
        else
        {
            printf("Read and validate unsuccessful\n");
            return e_failure;
        }
    }
    else
    {
        printf("Error: Unsupported operation\n");
        return e_failure;
    }
    return e_success;  
}