// sub_39D73 @ 0x39d73 size 0xe
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_39D73(char a1, int a2)
{
  *(_BYTE *)(a2 + 22) = a1;
  return a2;
}

