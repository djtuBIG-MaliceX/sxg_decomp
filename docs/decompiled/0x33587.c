// sub_33587 @ 0x33587 size 0x11
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_33587(int a1, char a2)
{
  *(_BYTE *)(a1 + 201) = a2;
  return a2;
}

