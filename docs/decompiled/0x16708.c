// sub_16708 @ 0x16708 size 0x2b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_16708(int *a1, _DWORD *a2, unsigned int a3)
{
  unsigned int v5; // ecx
  int result; // eax

  __asm { pushaw }
  v5 = a3 >> 2;
  do
  {
    result = *a1++;
    *a2++ = result;
    --v5;
  }
  while ( v5 != 0 );
  __asm { popaw }
  return result;
}

