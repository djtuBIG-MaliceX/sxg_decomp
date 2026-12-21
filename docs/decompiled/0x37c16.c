// sub_37C16 @ 0x37c16 size 0x37
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_37C16(int a1)
{
  sub_37B39(a1);
  *(_BYTE *)(a1 + 124) &= ~1u;
  sub_356EB(*(_WORD *)a1);
  *(_BYTE *)(a1 + 136) = 0;
  *(_WORD *)(a1 + 22) = 0;
  *(_WORD *)(a1 + 24) = 0;
  *(_BYTE *)(a1 + 114) = 0;
  *(_BYTE *)(a1 + 2) = 0;
  *(_BYTE *)(a1 + 107) = 62;
  return 0;
}

