// sub_34DE1 @ 0x34de1 size 0xe
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_34DE1(char a1, int a2)
{
  *(_BYTE *)(a2 + 19) = a1;
  return a2;
}

