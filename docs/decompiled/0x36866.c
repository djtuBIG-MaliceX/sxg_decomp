// sub_36866 @ 0x36866 size 0x10b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_36866(int a1)
{
  __int16 result; // ax
  __int16 v2; // ax
  __int16 v3; // dx
  __int16 v4; // si
  __int16 v5; // si
  __int16 v6; // di
  __int16 v7; // dx
  __int16 v8; // ax
  __int16 v9; // bx
  __int16 v10; // si
  int v11; // eax
  __int16 v12; // bx
  __int16 v13; // si
  int v14; // eax

  if ( *(_BYTE *)(*(_DWORD *)(a1 + 36) + 97) == 0 )
  {
    result = *(_WORD *)(a1 + 22);
    *(_WORD *)(a1 + 24) = result;
    return result;
  }
  v2 = word_4F318[*(unsigned __int8 *)(*(_DWORD *)(a1 + 36) + 97)];
  if ( *(unsigned __int8 *)(*(_DWORD *)(a1 + 36) + 97) >= 0x18u )
  {
    v6 = 2 * (unsigned __int8)word_4F318[*(unsigned __int8 *)(*(_DWORD *)(a1 + 36) + 97)];
    v7 = *(_WORD *)(a1 + 24);
    v8 = 2 * (v2 >> 8);
    if ( *(__int16 *)(a1 + 22) <= v7 )
    {
      *(_WORD *)(a1 + 56) -= v6;
      v12 = *(_WORD *)(a1 + 56);
      v13 = v7 - v8;
      v14 = v12 / 256;
      *(_WORD *)(a1 + 24) = v13;
      if ( v14 != 0 )
      {
        *(_WORD *)(a1 + 24) = v14 + v13;
        *(_WORD *)(a1 + 56) = (unsigned __int8)v12;
      }
      result = *(_WORD *)(a1 + 22);
      if ( result <= *(__int16 *)(a1 + 24) )
        return result;
    }
    else
    {
      *(_WORD *)(a1 + 56) += v6;
      v9 = *(_WORD *)(a1 + 56);
      v10 = v7 + v8;
      v11 = v9 / 256;
      *(_WORD *)(a1 + 24) = v10;
      if ( v11 != 0 )
      {
        *(_WORD *)(a1 + 24) = v11 + v10;
        *(_WORD *)(a1 + 56) = (unsigned __int8)v9;
      }
      result = *(_WORD *)(a1 + 22);
      if ( result >= *(__int16 *)(a1 + 24) )
        return result;
    }
    *(_WORD *)(a1 + 24) = result;
    return result;
  }
  v3 = *(_WORD *)(a1 + 22);
  v4 = *(_WORD *)(a1 + 24);
  result = 2 * v2;
  if ( v3 > v4 )
  {
    result += v4;
    *(_WORD *)(a1 + 24) = result;
    if ( v3 >= result )
      return result;
    goto LABEL_6;
  }
  v5 = v4 - result;
  *(_WORD *)(a1 + 24) = v5;
  if ( v3 > v5 )
LABEL_6:
    *(_WORD *)(a1 + 24) = v3;
  return result;
}

