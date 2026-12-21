// sub_31AD9 @ 0x31ad9 size 0x43
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_31AD9(const void *a1)
{
  int v1; // edx
  int i; // ecx
  int v3; // esi
  int result; // eax
  int v5; // ecx
  int v6; // edx
  _BYTE v7[100]; // [esp+8h] [ebp-64h] BYREF

  sub_27F27(v7, a1, 0x64u);
  v1 = 100;
  for ( i = 0; i < 17; i = v5 + 1 )
  {
    v3 = *(_DWORD *)&v7[4 * i + 32];
    if ( v3 != 0 )
    {
      result = sub_31A23((int)a1 + v1, i);
      v1 = v3 + v6;
    }
    else
    {
      result = sub_31A23(0, i);
    }
  }
  return result;
}

