// sub_39D57 @ 0x39d57 size 0xe
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_39D57(char a1, int a2)
{
  *(_BYTE *)(a2 + 27) = a1;
  return a2;
}

