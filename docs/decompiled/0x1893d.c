// sub_1893D @ 0x1893d size 0x3f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1893D(int a1)
{
  int v1; // esi

  v1 = *(_DWORD *)(a1 + 16);
  sub_27F76(1);
  sub_173B3(4, 0, 1);
  sub_28F14();
  sub_173B3(4, v1 - *(_DWORD *)(a1 + 16), 0);
  return sub_27F76(0);
}

