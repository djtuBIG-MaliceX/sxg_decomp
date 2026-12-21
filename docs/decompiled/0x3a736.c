// sub_3A736 @ 0x3a736 size 0x3f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3A736(_BYTE *a1, char *a2)
{
  int v2; // edx
  int v3; // ecx
  __int16 v4; // ax
  int v5; // edx

  sub_3A1EF(a1, (int)a2);
  v4 = sub_3A030(v3, v2, *a2);
  if ( v4 != 0 )
  {
    if ( *(_BYTE *)(v5 + 213) != 0 )
      LOBYTE(v4) = sub_3A263((__int16 *)v5, (unsigned __int8 *)a2);
    else
      LOBYTE(v4) = sub_3A0A1((_BYTE *)v5);
  }
  return v4;
}

