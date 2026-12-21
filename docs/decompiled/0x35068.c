// sub_35068 @ 0x35068 size 0x2b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_35068(int a1)
{
  char result; // al

  result = *(_BYTE *)(a1 + 304) & 0xF0;
  if ( result != 0 )
  {
    if ( result == 16 )
      return sub_34F77(a1);
  }
  else
  {
    result = sub_3B168(a1);
    *(_BYTE *)(a1 + 323) = 0;
  }
  return result;
}

