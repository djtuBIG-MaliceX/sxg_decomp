// sub_27EB8 @ 0x27eb8 size 0x3c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_27EB8(unsigned int a1, unsigned int a2, int *a3)
{
  int v3; // esi
  int v4; // ecx
  int v5; // eax

  v3 = 0;
  if ( a2 != 0 )
    v3 = a1 / a2;
  v4 = sub_16220() != 0 ? 4 : 8;
  v5 = (((v3 << v4) - *a3) >> v4) + *a3;
  *a3 = v5;
  return v5 >> v4;
}

