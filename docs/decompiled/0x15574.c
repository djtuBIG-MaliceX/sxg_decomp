// sub_15574 @ 0x15574 size 0x4f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_15574(int a1, int a2, int a3, int a4, int a5)
{
  int result; // eax

  sub_15C5F(a1, a2, a3, a4, a5);
  sub_15B50(17, (PCSZ)5, 0);
  result = sub_15B50(17, (PCSZ)0x20, 0);
  dword_57368 = 0;
  dword_5736C = 0;
  *(_DWORD *)dword_57370 = 0;
  dword_57374 = (int)&unk_56F18;
  return result;
}

