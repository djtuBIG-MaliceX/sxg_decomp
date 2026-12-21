// sub_33D82 @ 0x33d82 size 0x19
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_33D82(int a1, int a2)
{
  int result; // eax

  result = a2;
  if ( *(_BYTE *)(a2 + 55) != 0 )
    return sub_342BA(a2, 66, a1);
  return result;
}

