// sub_338A8 @ 0x338a8 size 0x76
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __thiscall sub_338A8(int this, unsigned __int8 a2, unsigned __int8 a3)
{
  _BYTE *v3; // esi
  int v4; // ecx
  __int16 v5; // ax
  __int16 v6; // ax
  __int16 v7; // ax

  if ( byte_CF1E0 == 0 && a2 >= 0xDu && a2 <= 0x5Bu && *(_BYTE *)(this + 7) > 1u )
  {
    v3 = (_BYTE *)(*(_DWORD *)(this + 244) + 16 * (a2 - 13));
    v4 = *(_DWORD *)(this + 248);
    v5 = *(_WORD *)(v4 + 2 * a2);
    if ( v5 == -1 )
      v6 = 60;
    else
      v6 = *(unsigned __int8 *)sub_39EBB(v5, v4);
    v7 = a3 + v6 - 64;
    if ( v7 >= 0 )
    {
      if ( v7 > 127 )
        LOBYTE(v7) = 127;
    }
    else
    {
      LOBYTE(v7) = 0;
    }
    *v3 = v7;
  }
}

