// sub_3A1EF @ 0x3a1ef size 0x2e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3A1EF(_BYTE *a1, int a2)
{
  int result; // eax

  result = a2;
  *(_BYTE *)(a2 + 15) = 0;
  if ( a1[204] == 1 && (a1[96] == 0 || a1[5] == 1 && *(_BYTE *)(a2 + 17) == 1) )
    *(_BYTE *)(a2 + 15) = 1;
  return result;
}

