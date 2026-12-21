// sub_37B96 @ 0x37b96 size 0x14
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_37B96(int a1)
{
  *(_BYTE *)(a1 + 124) &= ~1u;
  return sub_356EB(*(_WORD *)a1);
}

