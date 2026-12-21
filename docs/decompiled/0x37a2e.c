// sub_37A2E @ 0x37a2e size 0x14
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_37A2E(int a1)
{
  *(_BYTE *)(a1 + 124) |= 1u;
  return sub_35696(*(_WORD *)a1);
}

