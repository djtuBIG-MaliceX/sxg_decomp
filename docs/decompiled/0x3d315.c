// sub_3D315 @ 0x3d315 size 0xfe
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned __int16 __stdcall sub_3D315(int a1)
{
  unsigned __int16 result; // ax
  unsigned __int16 v2; // cx
  __int16 v3; // cx
  unsigned __int8 v4; // dl
  unsigned __int8 v5; // cl
  unsigned __int8 v6; // bl
  char *v7; // esi
  int i; // edi
  char *v9; // eax
  unsigned __int8 v10; // [esp+Bh] [ebp+Bh]

  result = a1;
  *(_BYTE *)(*(unsigned __int16 *)(a1 + 292) + a1 + 330) = *(_BYTE *)(a1 + 313);
  v2 = *(_WORD *)(a1 + 292);
  if ( v2 >= 2u )
  {
    v4 = *(_BYTE *)(a1 + 331);
    *(_WORD *)(a1 + 292) = v2 - 1;
    v5 = *(_BYTE *)(a1 + 330) & 0xF;
    v6 = *(_BYTE *)(a1 + 332);
    v10 = v4;
    if ( v4 <= 5u )
    {
      v7 = &byte_502C8[v5];
      for ( i = 4; i != 0; --i )
      {
        result = (unsigned __int8)*v7;
        if ( result < 0x7Fu )
        {
          v9 = &byte_CF260[288 * (unsigned __int8)*v7];
          if ( v10 != 0 )
          {
            switch ( v10 )
            {
              case 1u:
                v9[71] = v6;
                break;
              case 2u:
                v9[72] = v6;
                break;
              case 3u:
                v9[73] = v6;
                break;
              case 4u:
                v9[74] = byte_51EA0[v6];
                break;
              case 5u:
                v9[75] = byte_51F20[v6];
                break;
              default:
                break;
            }
          }
          else
          {
            if ( v6 <= 0x58u )
            {
              if ( v6 < 0x28u )
                v6 = 40;
            }
            else
            {
              v6 = 88;
            }
            v9[70] = v6;
          }
          result = sub_3431F((int)v9);
        }
        v7 += 16;
      }
    }
  }
  else
  {
    v3 = v2 + 1;
    *(_WORD *)(a1 + 292) = v3;
    if ( v3 == 1 )
      return sub_3D241(a1);
  }
  return result;
}

