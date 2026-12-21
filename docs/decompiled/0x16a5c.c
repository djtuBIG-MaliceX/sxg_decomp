// sub_16A5C @ 0x16a5c size 0x46
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_16A5C(int a1, int a2)
{
  int v2; // ecx
  unsigned int *v3; // edx
  unsigned int i; // esi

  --*(int *)((char *)&dword_6E0B4 + a1);
  v2 = a2;
  v3 = (unsigned int *)((char *)&dword_6B830[a2] + a1);
  for ( i = *v3; v2 < *(int *)((char *)&dword_6E0B4 + a1); ++v3 )
  {
    *v3 = v3[1];
    ++v2;
  }
  *(int *)((char *)&dword_6B830[v2] + a1) = i;
  return sub_16962(i, a1);
}

