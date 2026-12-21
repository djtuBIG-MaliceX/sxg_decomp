// sub_3CC53 @ 0x3cc53 size 0x64
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_BYTE *__stdcall sub_3CC53(_BYTE *a1)
{
  _BYTE *result; // eax

  result = a1;
  if ( a1[300] == 67 )
  {
    if ( a1[301] == 76 )
    {
      if ( byte_CF1E0 == 1 )
      {
        result = a1 + 256;
        if ( a1[256] >= 0xAu )
          *result = byte_CF1E0;
      }
      else if ( byte_CF1E0 == 0 )
      {
        result = a1 + 256;
        if ( a1[256] == 1 )
          *result = 2;
      }
    }
  }
  else if ( a1[256] != 0 )
  {
    if ( a1[256] == 1 )
      a1[256] = 2;
    else
      a1[256] = 3;
  }
  return result;
}

