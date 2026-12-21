// sub_30203 @ 0x30203 size 0x1b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_30203(int a1, int a2)
{
  int v2; // eax

  v2 = sub_2FE98(a1, a2);
  if ( v2 != 0 )
    return *(_DWORD *)(v2 + 52);
  else
    return 0;
}

