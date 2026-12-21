// sub_33DF4 @ 0x33df4 size 0x18
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_33DF4(unsigned __int8 a1, int a2)
{
  int result; // eax

  if ( a1 <= 0x10u )
  {
    *(_BYTE *)(a2 + 5) = 0;
    return sub_33546(a2);
  }
  return result;
}

