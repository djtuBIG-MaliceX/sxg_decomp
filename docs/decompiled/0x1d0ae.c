// sub_1D0AE @ 0x1d0ae size 0x115
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 sub_1D0AE()
{
  unsigned __int16 v0; // ax
  __int16 *v1; // esi
  __int16 v2; // di
  __int16 v3; // ax
  int v4; // ebx
  __int16 v5; // dx
  __int16 result; // ax
  __int16 v7; // cx
  int v8; // ecx
  bool v9; // zf
  int v10; // [esp+0h] [ebp-10h]
  int v11; // [esp+4h] [ebp-Ch]
  int v12; // [esp+8h] [ebp-8h]
  int v13; // [esp+Ch] [ebp-4h]

  if ( BYTE2(dword_CB909) == 3 )
  {
    v0 = dword_CBB50 + 6;
  }
  else
  {
    v0 = dword_CBB50;
    if ( BYTE2(dword_CB909) == 4 )
      v0 = dword_CBB50 + 8;
  }
  v11 = (unsigned __int8)byte_48380[HIWORD(dword_CBB50)];
  v1 = (__int16 *)((char *)&unk_48410 + 56 * v0);
  v2 = (unsigned __int8)byte_48400[HIWORD(dword_CBB62)] - 128;
  v3 = sub_1EE5C(word_4BC20[(unsigned __int16)word_CBB56]);
  v4 = 0xFFFF - (unsigned __int16)word_CB90E;
  v12 = 14;
  v13 = 0;
  v10 = (unsigned __int16)(dword_CBAEA + v3);
  do
  {
    if ( v10 + v11 * (unsigned __int16)sub_1EEB4(*v1) / 10 > v4 )
    {
      v7 = v4;
      result = 0;
    }
    else
    {
      v5 = v1[1];
      if ( v5 <= 0 )
        result = -sub_1D08E(v2 - v5) & 0x3FF;
      else
        result = sub_1D08E(v5 + v2);
    }
    word_CBA90[(unsigned __int8)a21908765[v13]] = v7;
    v8 = (unsigned __int8)byte_48314[v13++];
    v1 += 2;
    v9 = v12-- == 1;
    word_CB910[v8] = result;
  }
  while ( !v9 );
  return result;
}

