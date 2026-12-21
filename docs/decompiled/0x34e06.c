// sub_34E06 @ 0x34e06 size 0xe
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_34E06(char a1, int a2)
{
  *(_BYTE *)(a2 + 18) = a1;
  return a2;
}

