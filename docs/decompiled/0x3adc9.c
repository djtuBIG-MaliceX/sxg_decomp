// sub_3ADC9 @ 0x3adc9 size 0x57
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3ADC9(int a1)
{
  *(_BYTE *)(a1 + 219) = 0;
  *(_BYTE *)(a1 + 218) = 0;
  *(_BYTE *)(a1 + 213) = 0;
  *(_BYTE *)(a1 + 200) = 0;
  *(_BYTE *)(a1 + 204) = 0;
  *(_WORD *)(a1 + 198) = 0;
  *(_WORD *)(a1 + 196) = 0;
  *(_BYTE *)(a1 + 203) = 60;
  sub_33587(a1, 0);
  *(_DWORD *)(a1 + 214) = -1;
  return sub_394A5(a1);
}

