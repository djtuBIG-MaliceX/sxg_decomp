// sub_16AA2 @ 0x16aa2 size 0x63
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_16AA2(int a1, int a2)
{
  int v2; // edi
  int result; // eax
  char *v4; // ebx
  int v5; // edx
  int v6; // ecx

  v2 = 0;
  result = 0;
  if ( *(int *)((char *)&dword_6E0B4 + a1) > 0 )
  {
    v4 = (char *)dword_6B830 + a1;
    do
    {
      v5 = *(_DWORD *)v4;
      if ( (*(_BYTE *)(*(_DWORD *)v4 + 25) & 2) != 0 )
        v6 = *(_DWORD *)(v5 + 48) - 2 * *(_DWORD *)(v5 + 320);
      else
        v6 = *(_DWORD *)(v5 + 48) - *(_DWORD *)(v5 + 320);
      if ( v6 == a2 )
      {
        sub_16A5C(a1, v2);
        result = 1;
      }
      ++v2;
      v4 += 4;
    }
    while ( v2 < *(int *)((char *)&dword_6E0B4 + a1) );
  }
  return result;
}

