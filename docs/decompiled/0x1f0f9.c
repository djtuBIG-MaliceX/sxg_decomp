// sub_1F0F9 @ 0x1f0f9 size 0x14a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1F0F9(
        unsigned __int16 a1,
        __int16 a2,
        unsigned __int16 a3,
        unsigned __int8 a4,
        int a5,
        unsigned __int8 *a6)
{
  unsigned __int16 *v7; // ecx
  unsigned __int16 v8; // ax
  __int16 v9; // ax
  unsigned __int8 *v10; // edx
  int v11; // ecx
  _WORD *v12; // ecx
  __int16 v13; // ax
  __int16 v14; // di
  unsigned __int8 *v15; // ebx
  int v16; // esi
  int v17; // esi
  __int16 v18; // ax
  unsigned __int8 *v19; // edx
  int result; // eax
  __int16 v21; // [esp+0h] [ebp-10h]
  int v22; // [esp+4h] [ebp-Ch]
  unsigned __int8 v24; // [esp+1Bh] [ebp+Bh]
  unsigned __int8 i; // [esp+27h] [ebp+17h]

  if ( a1 > 3u )
    a1 = 3;
  v24 = byte_4B678[a1];
  v7 = (unsigned __int16 *)((char *)&unk_4B5F8 + 16 * a3);
  for ( i = 0; i < 4u; ++i )
  {
    if ( i != 3 || a2 != 0 )
      v8 = *v7;
    else
      v8 = *(v7 - 2);
    v9 = sub_1EEB4(v8);
    v12 = (_WORD *)(v11 + 2);
    if ( v9 == 0 )
      v9 = 1;
    v13 = word_CBA90[*a6] + v9;
    v14 = *v12;
    v15 = a6 + 1;
    v16 = *v15;
    a6 = v15 + 1;
    v7 = v12 + 1;
    word_CBA90[v16] = v13;
    if ( (v24 & 1) != 0 )
    {
      v17 = -v14 >> 2;
      v21 = v17;
      HIWORD(v22) = v14;
      LOWORD(v22) = 128 - v17;
      v18 = 512 - v14;
    }
    else
    {
      v18 = 0;
      LOWORD(v17) = 128;
      v21 = 128;
      v22 = 0;
    }
    if ( (a4 & 1) != 0 )
    {
      LOWORD(v22) = 2 * v22;
      v21 = 2 * v17;
    }
    v24 >>= 1;
    a4 >>= 1;
    word_CB910[*v10] = v21 & 0x3FF;
    v19 = v10 + 1;
    word_CB910[*v19++] = v22 & 0x3FF;
    word_CB910[*v19] = v18 & 0x3FF;
    result = v19[1];
    word_CB910[result] = HIWORD(v22) & 0x3FF;
  }
  return result;
}

