// sub_1EF4F @ 0x1ef4f size 0x115
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1EF4F(unsigned __int16 a1, unsigned __int16 a2, unsigned __int8 *a3)
{
  unsigned __int16 *v3; // edx
  __int16 *v4; // ebx
  int v6; // edx
  __int16 v7; // ax
  int v8; // ecx
  int v9; // edx
  int v10; // ecx
  __int16 v11; // si
  unsigned __int8 *v12; // edi
  int v13; // ebx
  unsigned __int8 *v14; // edi
  int v15; // ebx
  __int16 v16; // si
  __int16 v17; // ax
  unsigned __int8 *v18; // edi
  int result; // eax
  __int16 *v20; // [esp+Ch] [ebp-4h]
  unsigned __int16 v21; // [esp+18h] [ebp+8h]
  unsigned __int8 v22; // [esp+1Fh] [ebp+Fh]
  __int16 v23; // [esp+20h] [ebp+10h]

  v3 = (unsigned __int16 *)((char *)&unk_4B2F0 + 16 * a2);
  v22 = 0;
  v4 = &word_4B330;
  v21 = (unsigned __int8)byte_4B338[a1];
  v20 = &word_4B330;
  do
  {
    v23 = sub_1EEB4(*v3);
    v7 = sub_1EEB4(*(_WORD *)(v6 + 2));
    v3 = (unsigned __int16 *)(v9 + 2);
    if ( byte_CBB90 != 0 )
    {
      if ( byte_CBB90 == 1 )
      {
        v8 = (v21 * (unsigned __int16)*v4) >> 8;
      }
      else
      {
        if ( byte_CBB90 == 2 )
        {
          v10 = v21 * (unsigned __int16)*v4;
        }
        else
        {
          if ( byte_CBB90 != 3 )
            goto LABEL_11;
          v10 = 3 * v21 * (unsigned __int16)*v4;
        }
        v8 = v10 >> 9;
      }
    }
    else
    {
      v8 = (v21 * (unsigned __int16)*v4) >> 7;
    }
LABEL_11:
    v11 = word_CBA90[*a3];
    v12 = a3 + 1;
    v13 = *v12;
    v14 = v12 + 1;
    word_CBA90[v13] = v11 + v7;
    v15 = *v14;
    if ( (v22 & 1) != 0 )
    {
      word_CBA90[v15] = v23 + v11 + v8;
      v16 = v23 + v11;
    }
    else
    {
      v17 = v11 + v23;
      v16 = v23 + v8 + v11;
      word_CBA90[v15] = v17;
    }
    v18 = v14 + 1;
    result = *v18;
    a3 = v18 + 1;
    ++v22;
    v4 = v20 + 1;
    word_CBA90[result] = v16;
    ++v20;
  }
  while ( v22 < 4u );
  return result;
}

