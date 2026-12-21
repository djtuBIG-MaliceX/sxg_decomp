// sub_16D60 @ 0x16d60 size 0x84
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_16D60(int a1, int a2)
{
  char *v2; // edi
  _DWORD *v3; // eax
  int v4; // ecx
  int v5; // eax

  v2 = (char *)&dword_6B030[a2] + a1;
  v3 = *(_DWORD **)v2;
  v4 = *(_DWORD *)(*(_DWORD *)v2 + 64);
  v3[6] |= 0x20u;
  v3[70] = v4;
  v3[69] = v4;
  v3[73] = 134152192;
  v3[72] = 134152192;
  sub_16858(a1, a2);
  if ( *(int *)((char *)&dword_6E0B4 + a1) == 512 )
    sub_16A5C(a1, 0);
  v5 = *(_DWORD *)v2;
  *(_DWORD *)v2 = *(int *)((char *)&dword_6B830[*(int *)((char *)&dword_6E0B4 + a1)] + a1);
  *(int *)((char *)&dword_6B830[(*(int *)((char *)&dword_6E0B4 + a1))++] + a1) = v5;
  return sub_16A20(a1, a2);
}

