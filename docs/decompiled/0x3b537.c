// sub_3B537 @ 0x3b537 size 0x84
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
bool __thiscall sub_3B537(int this)
{
  _DWORD *v1; // edx
  char v2; // al
  int *v4; // eax
  int v5; // eax

  v1 = *(_DWORD **)(this + 268);
  v2 = *(_BYTE *)(*(unsigned __int8 *)(this + 306) + v1[3]);
  if ( v2 == -1 )
    return false;
  if ( v2 < 0 )
  {
    v2 = *(_BYTE *)((unsigned __int16)(*(unsigned __int8 *)(this + 307) + ((v2 & 0x7F) << 7)) + v1[4]);
    if ( v2 == -1 )
      return false;
    if ( v2 < 0 )
    {
      v2 = *(_BYTE *)((unsigned __int16)(*(unsigned __int8 *)(this + 309) + ((v2 & 0x7F) << 7)) + v1[5]);
      if ( v2 == -1 )
        return false;
    }
  }
  v4 = (int *)(v1[2] + 16 * (unsigned __int8)v2);
  *(_DWORD *)(this + 272) = v4;
  v5 = *v4;
  *(_DWORD *)(this + 276) = v5;
  return v5 != 0;
}

