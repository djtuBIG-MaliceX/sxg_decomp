// sub_36A99 @ 0x36a99 size 0x4d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_36A99(char *a1)
{
  char *v1; // esi
  _BYTE *v2; // eax
  int v3; // edi

  v1 = a1;
  LOWORD(v2) = (unsigned __int8)a1[128];
  if ( a1[128] != 0 )
  {
    v3 = (unsigned __int8)a1[128];
    do
    {
      v2 = v1 + 135;
      if ( v1[135] != 0 )
      {
        *v2 = 3;
      }
      else
      {
        sub_37B76(v1);
        LOWORD(v2) = sub_3952A(v1);
      }
      v1 = (char *)&unk_D3A80 + 148 * *((__int16 *)v1 + 65);
      --v3;
    }
    while ( v3 != 0 );
  }
  return (__int16)v2;
}

