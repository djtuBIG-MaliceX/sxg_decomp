// sub_188FE @ 0x188fe size 0x3f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_188FE(int a1)
{
  int v1; // esi

  v1 = *(_DWORD *)(a1 + 16);
  sub_27F76(1);
  sub_173B3(4, 0, 1);
  sub_28484();
  sub_173B3(4, v1 - *(_DWORD *)(a1 + 16), 0);
  return sub_27F76(0);
}

