// sub_33E24 @ 0x33e24 size 0x6c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_33E24(char a1, int a2)
{
  int result; // eax

  if ( a1 == 0 )
  {
    *(_WORD *)(a2 + 110) = 0x2000;
    sub_3459E(a2);
    *(_BYTE *)(a2 + 109) = 0;
    memset((void *)(a2 + 112), 0, 0x3Cu);
    *(_WORD *)(a2 + 172) = 0;
    *(_BYTE *)(a2 + 107) = 0;
    *(_BYTE *)(a2 + 108) = 127;
    sub_376C6(a2);
    *(_BYTE *)(a2 + 192) = 0;
    *(_BYTE *)(a2 + 96) = 0;
    *(_BYTE *)(a2 + 193) = 60;
    sub_33D50((_BYTE *)a2);
    sub_342BA(a2, 64, 0);
    sub_342BA(a2, 66, 0);
    return sub_3431F(a2);
  }
  return result;
}

