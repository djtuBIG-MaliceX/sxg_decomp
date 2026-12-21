// sub_39D65 @ 0x39d65 size 0xe
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_39D65(char a1, int a2)
{
  *(_BYTE *)(a2 + 21) = a1;
  return a2;
}

