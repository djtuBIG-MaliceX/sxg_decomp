// sub_33964 @ 0x33964 size 0x373
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_33964(unsigned __int8 a1, int a2)
{
  unsigned __int8 v2; // bl
  char v3; // al
  char v4; // al
  char v5; // dl
  unsigned __int8 v6; // al
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // eax

  if ( (*(_BYTE *)(a2 + 179) & 4) == 0 || *(_BYTE *)(a2 + 47) != 1 || *(_BYTE *)(a2 + 177) != 0 )
    goto LABEL_18;
  switch ( *(_BYTE *)(a2 + 178) )
  {
    case 0:
      v4 = a1;
      if ( a1 > 0x18u )
        v4 = 24;
      *(_BYTE *)(a2 + 180) = v4;
      *(_BYTE *)(a2 + 35) = v4 + 64;
      goto LABEL_18;
    case 1:
      sub_337EA(a2, a1);
      goto LABEL_18;
    case 2:
      v3 = a1;
      if ( a1 < 0x28u )
      {
        v3 = 40;
      }
      else if ( a1 > 0x58u )
      {
        v3 = 88;
      }
      *(_BYTE *)(a2 + 180) = v3;
      *(_BYTE *)(a2 + 183) = v3 - 64;
      goto LABEL_18;
    case 5:
      v2 = a1;
      sub_39D8F(a1, a2);
LABEL_19:
      if ( (*(_BYTE *)(a2 + 176) & 4) != 0 && *(_BYTE *)(a2 + 48) == 1 )
      {
        v5 = *(_BYTE *)(a2 + 174);
        v6 = *(_BYTE *)(a2 + 175);
        switch ( v5 )
        {
          case 20:
            if ( byte_CF1E0 == 1 && v6 >= 0xDu && v6 <= 0x5Bu && *(_BYTE *)(a2 + 7) > 1u )
              *(_BYTE *)(16 * v6 + *(_DWORD *)(a2 + 244) - 197) = v2;
            break;
          case 21:
            if ( byte_CF1E0 == 1 && v6 >= 0xDu && v6 <= 0x5Bu && *(_BYTE *)(a2 + 7) > 1u )
              *(_BYTE *)(16 * v6 + *(_DWORD *)(a2 + 244) - 196) = v2;
            break;
          case 22:
            if ( byte_CF1E0 == 1 && v6 >= 0xDu && v6 <= 0x5Bu && *(_BYTE *)(a2 + 7) > 1u )
              *(_BYTE *)(16 * v6 + *(_DWORD *)(a2 + 244) - 195) = v2;
            break;
          case 23:
            sub_3386A(v2, a2, v6);
            break;
          case 24:
            if ( byte_CF1E0 == 1 )
            {
              if ( v6 >= 0xDu && v6 <= 0x5Bu && *(_BYTE *)(a2 + 7) > 1u )
                *(_BYTE *)(16 * (v6 - 13) + *(_DWORD *)(a2 + 244)) = v2;
            }
            else
            {
              sub_338A8(a2, v6, v2);
            }
            break;
          case 25:
            if ( byte_CF1E0 == 1 && v6 >= 0xDu && v6 <= 0x5Bu && *(_BYTE *)(a2 + 7) > 1u )
              *(_BYTE *)(16 * v6 + *(_DWORD *)(a2 + 244) - 207) = v2;
            break;
          case 26:
            if ( v6 >= 0xDu && v6 <= 0x5Bu && *(_BYTE *)(a2 + 7) > 1u )
            {
              *(_BYTE *)(16 * v6 + *(_DWORD *)(a2 + 244) - 206) = v2;
              sub_376C6(a2);
            }
            break;
          case 28:
            if ( v6 >= 0xDu && v6 <= 0x5Bu && *(_BYTE *)(a2 + 7) > 1u )
              *(_BYTE *)(16 * v6 + *(_DWORD *)(a2 + 244) - 204) = v2;
            break;
          case 29:
            if ( v6 >= 0xDu && v6 <= 0x5Bu && *(_BYTE *)(a2 + 7) > 1u )
              *(_BYTE *)(16 * v6 + *(_DWORD *)(a2 + 244) - 203) = v2;
            break;
          case 30:
            if ( v6 >= 0xDu && v6 <= 0x5Bu && *(_BYTE *)(a2 + 7) > 1u )
              *(_BYTE *)(16 * v6 + *(_DWORD *)(a2 + 244) - 202) = v2;
            break;
          case 31:
            if ( byte_CF1E0 == 1 && v6 >= 0xDu && v6 <= 0x5Bu && *(_BYTE *)(a2 + 7) > 1u )
              *(_BYTE *)(16 * v6 + *(_DWORD *)(a2 + 244) - 201) = v2;
            break;
          default:
            if ( v5 == 1 )
            {
              if ( v6 > 0x21u )
              {
                v10 = v6 - 99;
                if ( v10 != 0 )
                {
                  v11 = v10 - 1;
                  if ( v11 != 0 )
                  {
                    if ( v11 == 2 )
                      sub_33856(v2, a2);
                  }
                  else
                  {
                    *(_BYTE *)(a2 + 27) = v2;
                  }
                }
                else
                {
                  sub_33842(v2, a2);
                }
              }
              else if ( v6 == 33 )
              {
                *(_BYTE *)(a2 + 25) = v2;
              }
              else
              {
                v7 = v6 - 8;
                if ( v7 != 0 )
                {
                  v8 = v7 - 1;
                  if ( v8 != 0 )
                  {
                    v9 = v8 - 1;
                    if ( v9 != 0 )
                    {
                      if ( v9 == 22 )
                        *(_BYTE *)(a2 + 24) = v2;
                    }
                    else
                    {
                      *(_BYTE *)(a2 + 23) = v2;
                    }
                  }
                  else
                  {
                    *(_BYTE *)(a2 + 22) = v2;
                  }
                }
                else
                {
                  *(_BYTE *)(a2 + 21) = v2;
                }
              }
            }
            break;
        }
      }
      break;
    default:
LABEL_18:
      v2 = a1;
      goto LABEL_19;
  }
}

