// sub_34DD3 @ 0x34dd3 size 0xe
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_34DD3(char a1, int a2)
{
  *(_BYTE *)(a2 + 25) = a1;
  return a2;
}

