// sub_34DC5 @ 0x34dc5 size 0xe
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_34DC5(char a1, int a2)
{
  *(_BYTE *)(a2 + 24) = a1;
  return a2;
}

