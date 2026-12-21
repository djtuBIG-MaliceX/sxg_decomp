// sub_3FDBC @ 0x3fdbc size 0x6e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned __int8 __stdcall sub_3FDBC(_BYTE *a1)
{
  unsigned __int16 v2; // di
  unsigned __int8 v3; // bl
  int v5; // [esp+Ch] [ebp-4h]
  char v6; // [esp+1Bh] [ebp+Bh]

  LOBYTE(v5) = a1[304] >> 4;
  v2 = (unsigned __int8)a1[310]
     | (unsigned __int16)(((unsigned __int8)a1[307] | (unsigned __int16)(((unsigned __int8)a1[306] | 0x4C00) << 8)) << 8);
  v6 = sub_2FAB6(v2);
  v3 = a1[330];
  sub_2FAEB(v5, 0, v2, a1 + 330);
  sub_3FCCA(v6);
  return sub_3FCCA(v3);
}

