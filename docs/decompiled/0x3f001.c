// sub_3F001 @ 0x3f001 size 0xe
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3F001(int a1)
{
  *(_BYTE *)(a1 + 327) = 108;
  return a1;
}

