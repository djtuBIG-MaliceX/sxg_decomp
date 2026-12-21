// sub_32599 @ 0x32599 size 0x167
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char sub_32599()
{
  int v0; // ecx
  int v1; // edi
  int j; // ebx
  char *v3; // esi
  int v4; // esi
  int k; // edi
  unsigned __int16 *v6; // eax
  int v7; // esi
  int m; // edi
  unsigned __int16 *v9; // eax
  int v10; // esi
  int n; // edi
  char v12; // dl
  char v13; // bl
  char v14; // bl
  int i; // [esp+10h] [ebp-4h]

  for ( i = 16; i != 0; --i )
  {
    word_F4510 = sub_3244E((unsigned __int16)word_F4510);
    v1 = 0;
    for ( j = 16; j != 0; --j )
    {
      v3 = (char *)&unk_D3A80 + 148 * v1 + 148 * word_F4510;
      if ( v3[2] != 0 && v3[3] != 1 )
        sub_3245E(v0, (int)v3);
      v1 += 32;
    }
    word_F4514 = sub_3244E((unsigned __int16)word_F4514);
    v4 = 0;
    for ( k = 16; k != 0; --k )
    {
      v6 = (unsigned __int16 *)((char *)&unk_D3A80 + 148 * v4 + 148 * word_F4514);
      if ( *((_BYTE *)v6 + 2) != 0 && *((_BYTE *)v6 + 3) != 1 )
        sub_324E8(v6);
      v4 += 32;
    }
    word_F4514 = sub_3244E((unsigned __int16)word_F4514);
    v7 = 0;
    for ( m = 16; m != 0; --m )
    {
      v9 = (unsigned __int16 *)((char *)&unk_D3A80 + 148 * v7 + 148 * word_F4514);
      if ( *((_BYTE *)v9 + 2) != 0 && *((_BYTE *)v9 + 3) != 1 )
        LOBYTE(v9) = sub_324E8(v9);
      v7 += 32;
    }
    if ( (++word_F451C & 1) != 0 )
    {
      word_F4518 = sub_3244E((unsigned __int16)word_F4518);
      v10 = 0;
      for ( n = 16; n != 0; --n )
      {
        v9 = (unsigned __int16 *)((char *)&unk_D3A80 + 148 * v10 + 148 * word_F4518);
        v12 = *((_BYTE *)v9 + 2);
        if ( v12 != 0 && *((_BYTE *)v9 + 3) == 1 && *((_BYTE *)v9 + 141) == 0 )
        {
          v13 = *((_BYTE *)v9 + 144);
          if ( v13 != 0 )
          {
            v14 = v13 - 1;
            *((_BYTE *)v9 + 144) = v14;
            if ( v14 == 0 )
            {
              *((_BYTE *)v9 + 114) = 0;
              *((_BYTE *)v9 + 124) &= ~1u;
              *((_BYTE *)v9 + 2) = (v12 == 3) + 4;
              LOBYTE(v9) = sub_36B8B(v9);
            }
          }
        }
        v10 += 32;
      }
    }
  }
  return (char)v9;
}

