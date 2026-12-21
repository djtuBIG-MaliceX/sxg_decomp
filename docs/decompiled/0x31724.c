// sub_31724 @ 0x31724 size 0x6a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_31724(int *a1, int a2)
{
  int v2; // esi
  int v3; // eax
  int v4; // edi

  v2 = sub_2FC38(a2);
  if ( (v2 & 0x80000000) == 0x80000000 || (v2 & 0xFEFF00) == 8257536 )
    v3 = sub_31FAE(a2);
  else
    v3 = sub_31648(a2);
  v4 = v3;
  sub_309DC(v2 & 0xFFFFFF);
  if ( v4 == 0 )
    return -2147467259;
  *a1 = v4;
  return 0;
}

