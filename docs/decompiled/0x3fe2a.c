// sub_3FE2A @ 0x3fe2a size 0x7e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3FE2A(unsigned __int8 *a1)
{
  unsigned __int8 *v1; // edi
  int v2; // esi
  int v3; // esi
  unsigned __int16 v4; // ax
  int i; // edi
  unsigned __int8 v6; // al
  int v8; // [esp-8h] [ebp-14h]
  _BYTE v9[4]; // [esp+8h] [ebp-4h] BYREF

  v1 = a1;
  v2 = a1[310] | ((a1[307] | ((a1[306] | 0x4C00) << 8)) << 8);
  sub_2FB33((int)&a1);
  v8 = v2;
  v3 = 0;
  nullsub_5(1, 0, v8, (int)(v1 + 330));
  v4 = sub_2FB33((int)v9);
  if ( v4 != 0 )
  {
    for ( i = v4; i != 0; --i )
    {
      v6 = *((_BYTE *)&a1 + v3);
      if ( v6 != 127 )
        sub_3FCCA(v6);
      LOBYTE(v4) = v9[v3];
      if ( (_BYTE)v4 != 127 )
        LOBYTE(v4) = sub_3FCCA(v4);
      ++v3;
    }
  }
  return v4;
}

