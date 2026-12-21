// _rtforexpinf @ 0x14031 size 0xd
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
double __fastcall rtforexpinf(char a1)
{
  if ( a1 != 0 )
    JUMPOUT(0x141F6);
  return *(double *)&tbyte_56D20;
}

