// sub_3AD0E @ 0x3ad0e size 0xbb
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3AD0E(int a1)
{
  *(_BYTE *)(a1 + 104) = *(_BYTE *)(a1 + 1);
  *(_BYTE *)(a1 + 105) = *(_BYTE *)(a1 + 2);
  *(_BYTE *)(a1 + 106) = *(_BYTE *)(a1 + 3);
  *(_BYTE *)(a1 + 176) = 0;
  *(_BYTE *)(a1 + 179) = 0;
  *(_BYTE *)(a1 + 182) = 0;
  *(_BYTE *)(a1 + 175) = 127;
  *(_BYTE *)(a1 + 174) = 127;
  *(_BYTE *)(a1 + 178) = 127;
  *(_BYTE *)(a1 + 177) = 127;
  *(_BYTE *)(a1 + 107) = 0;
  *(_BYTE *)(a1 + 194) = 0;
  *(_BYTE *)(a1 + 195) = 0;
  *(_BYTE *)(a1 + 192) = 0;
  *(_BYTE *)(a1 + 109) = 0;
  *(_WORD *)(a1 + 110) = 0x2000;
  sub_3459E(a1);
  *(_BYTE *)(a1 + 193) = 60;
  *(_BYTE *)(a1 + 108) = 127;
  sub_376C6((char *)a1);
  *(_BYTE *)(a1 + 185) = 0;
  *(_BYTE *)(a1 + 184) = 0;
  *(_WORD *)(a1 + 186) = 0;
  *(_BYTE *)(a1 + 183) = 0;
  *(_BYTE *)(a1 + 181) = 0;
  *(_BYTE *)(a1 + 180) = 0;
  memset((void *)(a1 + 112), 0, 0x3Cu);
  *(_WORD *)(a1 + 172) = 0;
  return sub_36BE0(a1);
}

