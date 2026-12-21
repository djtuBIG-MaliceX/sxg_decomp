// sub_3D413 @ 0x3d413 size 0x123
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3D413(int a1)
{
  unsigned __int16 v2; // ax
  unsigned __int8 v3; // dl
  unsigned __int8 v4; // bl
  char *v5; // esi
  int i; // edi
  char *v7; // eax
  unsigned __int8 v9; // [esp+Bh] [ebp+Bh]

  *(_BYTE *)(*(unsigned __int16 *)(a1 + 292) + a1 + 330) = *(_BYTE *)(a1 + 313);
  v2 = *(_WORD *)(a1 + 292);
  if ( v2 >= 3u )
  {
    v3 = *(_BYTE *)(a1 + 331);
    *(_WORD *)(a1 + 292) = v2 - 1;
    LOBYTE(v2) = *(_BYTE *)(a1 + 330) & 0xF;
    v9 = *(_BYTE *)(a1 + 332);
    v4 = *(_BYTE *)(a1 + 333);
    if ( v3 != 0 && (v3 < 0x20u || v3 > 0x3Fu) && v3 < 0x60u && v9 <= 5u )
    {
      v5 = &byte_502C8[(unsigned __int8)v2];
      for ( i = 4; i != 0; --i )
      {
        v2 = (unsigned __int8)*v5;
        if ( v2 < 0x7Fu )
        {
          v7 = &byte_CF260[288 * (unsigned __int8)*v5];
          if ( v9 != 0 )
          {
            switch ( v9 )
            {
              case 1u:
                v7[91] = v4;
                break;
              case 2u:
                v7[92] = v4;
                break;
              case 3u:
                v7[93] = v4;
                break;
              case 4u:
                v7[94] = byte_51EA0[v4];
                break;
              case 5u:
                v7[95] = byte_51F20[v4];
                break;
              default:
                break;
            }
          }
          else
          {
            if ( v4 <= 0x58u )
            {
              if ( v4 < 0x28u )
                v4 = 40;
            }
            else
            {
              v4 = 88;
            }
            v7[90] = v4;
          }
          LOBYTE(v2) = sub_3431F((int)v7);
        }
        v5 += 16;
      }
    }
  }
  else
  {
    *(_WORD *)(a1 + 292) = ++v2;
    if ( v2 == 2 )
      LOBYTE(v2) = sub_3D296((char *)a1);
  }
  return v2;
}

