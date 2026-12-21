// sub_3C272 @ 0x3c272 size 0x5a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __thiscall sub_3C272(int this, unsigned __int8 a2)
{
  __int16 v2; // ax
  __int16 v3; // ax
  __int16 v4; // cx
  char v6; // [esp+0h] [ebp-4h]

  v2 = *(unsigned __int8 *)(*(_DWORD *)(this + 36) + 27) - 64;
  if ( v2 > 0 )
    v3 = (unsigned __int8)((unsigned __int16)(112 * v2) >> 8);
  else
    v3 = v2 >> 2;
  v4 = a2 + *(char *)(this + 106) - v3;
  v6 = v4;
  if ( v4 <= 63 )
  {
    if ( v4 < 0 )
      v6 = 0;
  }
  else
  {
    v6 = 63;
  }
  return 2 * v6;
}

