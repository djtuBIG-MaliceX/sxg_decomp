// sub_18D6E @ 0x18d6e size 0x4c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
float *__stdcall sub_18D6E(float *a1, int a2, int a3, int a4)
{
  float *v4; // edi
  int *v5; // ebx

  v4 = a1;
  if ( a4 != 4 )
  {
    v5 = dword_C75C0;
    do
    {
      sub_18D3F(a3, a4, v4, v5, flt_C55C0);
      sub_166C1((int)flt_C55C0, (int)v4, a3);
      v5 += 2;
      v4 += 2048;
    }
    while ( (int)v5 < (int)&unk_C75E0 );
  }
  return a1;
}

