// sub_3CA59 @ 0x3ca59 size 0x66
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3CA59(__int16 a1)
{
  __int16 v1; // cx
  __int16 v2; // cx

  v1 = a1;
  if ( a1 >= -1024 )
  {
    if ( a1 > 1023 )
      v1 = 1023;
  }
  else
  {
    v1 = -1024;
  }
  word_CF24E = v1;
  v2 = v1 + 1024;
  byte_CF1D8 = v2 / 4096;
  byte_CF1D9 = HIBYTE(v2) & 0xF;
  byte_CF1DA = ((char)v2 >> 4) & 0xF;
  byte_CF1DB = v2 & 0xF;
  return sub_3447B();
}

