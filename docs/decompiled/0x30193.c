// sub_30193 @ 0x30193 size 0x1b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_30193(int a1, int a2)
{
  int v2; // eax

  v2 = sub_2FE98(a1, a2);
  if ( v2 != 0 )
    return *(_DWORD *)(v2 + 32);
  else
    return 0;
}

