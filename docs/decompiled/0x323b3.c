// sub_323B3 @ 0x323b3 size 0x46
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_323B3()
{
  unsigned __int8 v0; // bl
  int result; // eax
  unsigned __int8 v2; // dl
  char v3; // cl
  char *v4; // esi

  v0 = 0;
  result = 0;
  do
  {
    v2 = 0;
    v3 = 0;
    v4 = &byte_CF264;
    do
    {
      if ( *v4 == v0 )
        byte_F34D0[v2++ + result] = v3;
      ++v3;
      v4 += 288;
    }
    while ( (unsigned __int8)v3 < 0x40u );
    byte_F34D0[v2 + result] = 127;
    ++v0;
    result += 65;
  }
  while ( v0 < 0x40u );
  return result;
}

