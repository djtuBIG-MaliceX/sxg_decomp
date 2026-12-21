// sub_39D81 @ 0x39d81 size 0xe
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_39D81(char a1, int a2)
{
  *(_BYTE *)(a2 + 23) = a1;
  return a2;
}

