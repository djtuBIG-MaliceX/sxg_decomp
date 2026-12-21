// sub_3F00F @ 0x3f00f size 0xe
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3F00F(int a1)
{
  *(_BYTE *)(a1 + 327) = 109;
  return a1;
}

