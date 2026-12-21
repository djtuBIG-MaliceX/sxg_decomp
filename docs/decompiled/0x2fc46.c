// sub_2FC46 @ 0x2fc46 size 0x48
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_2FC46(int a1, unsigned int *a2)
{
  int v2; // ecx
  unsigned int v3; // edx
  unsigned int v4; // ecx
  unsigned int v5; // edi

  v2 = *(_DWORD *)(a1 + 8);
  v3 = 0;
  *a2 = 0;
  v4 = *(_DWORD *)(a1 + 4 * v2 + 20);
  if ( v4 != 0 )
  {
    v5 = *(_DWORD *)(a1 + 8);
    while ( v3 < v5 && v4 < v5 )
    {
      v4 = *(_DWORD *)(*(_DWORD *)(a1 + 4 * v4 + 16) + a1 + 16);
      ++v3;
      if ( v4 == 0 )
        goto LABEL_6;
    }
    return -2005397209;
  }
  else
  {
LABEL_6:
    *a2 = v3;
    return 0;
  }
}

