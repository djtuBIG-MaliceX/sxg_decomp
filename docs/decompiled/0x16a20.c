// sub_16A20 @ 0x16a20 size 0x3c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_16A20(int a1, int a2)
{
  int result; // eax

  *(int *)((char *)&dword_6E070[a2 >> 5] + a1) &= ~(1 << (a2 & 0x1F));
  result = sub_16962(*(int *)((char *)&dword_6B030[a2] + a1), a1);
  --*(int *)((char *)&dword_6E0B0 + a1);
  return result;
}

