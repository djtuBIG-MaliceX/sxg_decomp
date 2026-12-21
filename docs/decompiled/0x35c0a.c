// sub_35C0A @ 0x35c0a size 0x3b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_35C0A(int a1, __int16 a2)
{
  __int16 v2; // ax
  char result; // al

  v2 = *(unsigned __int8 *)(*(_DWORD *)(a1 + 36) + 25) - 64;
  if ( v2 >= 0 )
  {
    if ( v2 < a2 )
      LOBYTE(v2) = a2;
  }
  else
  {
    v2 += a2;
    if ( v2 < 0 )
      LOBYTE(v2) = 0;
  }
  result = ((char)v2 >> 1) & 0x1F;
  *(_BYTE *)(a1 + 10) = result;
  byte_F45B0 = result;
  return result;
}

