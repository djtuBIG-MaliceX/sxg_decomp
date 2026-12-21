// sub_33707 @ 0x33707 size 0x14
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_33707(char a1, int a2)
{
  int result; // eax

  result = a2;
  if ( *(_BYTE *)(a2 + 49) != 0 )
    *(_BYTE *)(a2 + 107) = a1;
  return result;
}

