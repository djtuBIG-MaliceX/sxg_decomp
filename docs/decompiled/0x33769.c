// sub_33769 @ 0x33769 size 0x19
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_33769(unsigned __int8 a1, int a2)
{
  int result; // eax

  result = a2;
  if ( *(_BYTE *)(a2 + 54) != 0 )
    *(_BYTE *)(a2 + 96) = a1 >= 0x40u;
  return result;
}

