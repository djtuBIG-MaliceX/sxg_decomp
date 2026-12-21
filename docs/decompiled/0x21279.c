// sub_21279 @ 0x21279 size 0x2ce
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __fastcall sub_21279(unsigned __int16 a1, int a2, int *a3)
{
  int v3; // ebx
  int result; // eax
  unsigned int v5; // esi
  bool v6; // cc
  unsigned int v7; // eax
  int v8; // ecx
  int v9; // ecx
  int v10; // ecx
  int v11; // ecx
  int v12; // ecx
  int v13; // ecx
  int v14; // ecx
  unsigned __int16 v15; // dx
  int v16; // ecx
  int v17; // eax
  int v18; // [esp+Ch] [ebp-4h]

  if ( byte_CBB90 != 0 )
  {
    if ( byte_CBB90 == 1 )
    {
      v3 = 256;
      v18 = 1024;
      goto LABEL_9;
    }
    if ( byte_CBB90 == 2 )
    {
      v3 = 512;
      v18 = 512;
      goto LABEL_9;
    }
    if ( byte_CBB90 != 3 )
    {
      v3 = (int)a3;
      goto LABEL_9;
    }
  }
  v3 = 171;
  v18 = 1536;
LABEL_9:
  result = *a3;
  v5 = HIWORD(*a3);
  if ( a1 > 0x42u )
  {
    if ( a1 <= 0x54u )
    {
      if ( a1 != 84 && a1 != 70 && a1 != 72 )
      {
        if ( a1 <= 0x4Eu )
          goto LABEL_39;
        if ( a1 <= 0x50u )
          goto LABEL_19;
        if ( a1 != 82 )
          goto LABEL_39;
      }
LABEL_33:
      result *= 2;
      goto LABEL_92;
    }
    if ( a1 == 87 )
      goto LABEL_61;
    if ( a1 <= 0x5Fu )
      goto LABEL_39;
    if ( a1 > 0x61u )
    {
      if ( a1 > 0x68u )
      {
        v6 = a1 <= 0x6Au;
LABEL_18:
        if ( v6 )
          goto LABEL_19;
      }
LABEL_39:
      if ( byte_CB908 != 0 )
      {
        if ( byte_CB908 != 2 )
        {
          if ( byte_CB908 == 3
            && BYTE2(dword_CB909) != 0
            && (BYTE2(dword_CB909) <= 8u || BYTE2(dword_CB909) > 9u && BYTE2(dword_CB909) <= 0xCu) )
          {
            switch ( a1 )
            {
              case 0x8Fu:
              case 0x90u:
              case 0x91u:
              case 0x92u:
              case 0x93u:
              case 0x9Cu:
              case 0x9Du:
              case 0x9Eu:
              case 0x9Fu:
              case 0xA0u:
                goto LABEL_21;
              case 0xA2u:
              case 0xA4u:
              case 0xB0u:
              case 0xB2u:
                goto LABEL_33;
              case 0xBCu:
                goto LABEL_61;
              default:
                goto LABEL_92;
            }
          }
          goto LABEL_92;
        }
        if ( BYTE2(dword_CB909) < 5u || BYTE2(dword_CB909) > 8u )
          goto LABEL_92;
        if ( a1 <= 0x87u )
        {
          if ( a1 != 135 )
          {
            v8 = a1 - 118;
            if ( v8 != 0 )
            {
              v9 = v8 - 4;
              if ( v9 != 0 )
              {
                v10 = v9 - 3;
                if ( v10 != 0 )
                {
                  v11 = v10 - 3;
                  if ( v11 != 0 && v11 != 3 )
                    goto LABEL_92;
                }
              }
            }
          }
LABEL_56:
          result >>= 2;
          goto LABEL_92;
        }
        v12 = a1 - 138;
        if ( v12 == 0 )
          goto LABEL_56;
        v13 = v12 - 3;
        if ( v13 == 0 )
          goto LABEL_56;
        v14 = v13 - 3;
        if ( v14 == 0 )
          goto LABEL_56;
        if ( v14 != 44 )
          goto LABEL_92;
        goto LABEL_61;
      }
      if ( BYTE2(dword_CB909) > 0x11u )
      {
        if ( BYTE2(dword_CB909) != 19 )
        {
          if ( BYTE2(dword_CB909) <= 0x13u || BYTE2(dword_CB909) > 0x16u )
            goto LABEL_92;
          goto LABEL_72;
        }
      }
      else if ( BYTE2(dword_CB909) < 0xAu && BYTE2(dword_CB909) != 1 )
      {
        if ( BYTE2(dword_CB909) <= 1u || BYTE2(dword_CB909) > 9u )
          goto LABEL_92;
LABEL_72:
        switch ( a1 )
        {
          case 0x75u:
          case 0x85u:
          case 0x95u:
            goto LABEL_87;
          case 0x77u:
            goto LABEL_74;
          case 0x79u:
          case 0x88u:
          case 0xAAu:
          case 0xABu:
          case 0xAFu:
          case 0xB2u:
          case 0xB4u:
          case 0xB5u:
          case 0xB8u:
          case 0xB9u:
          case 0xBBu:
            goto LABEL_19;
          case 0xBCu:
            goto LABEL_61;
          default:
            goto LABEL_92;
        }
      }
      switch ( a1 )
      {
        case 0x6Du:
        case 0x70u:
          result >>= 2;
          break;
        case 0x6Eu:
        case 0x6Fu:
        case 0x74u:
        case 0x79u:
        case 0x7Au:
        case 0x84u:
        case 0x88u:
        case 0x89u:
        case 0x8Du:
        case 0x8Eu:
          goto LABEL_21;
        case 0x71u:
        case 0x72u:
        case 0x7Bu:
        case 0x7Cu:
        case 0x8Au:
        case 0x8Bu:
        case 0x8Fu:
        case 0x90u:
          v16 = (v3 * (unsigned int)(unsigned __int16)result) >> 7;
          if ( (_WORD)v5 != 0 )
          {
            LOWORD(v5) = v5 - 2;
            while ( (v16 & 0xFFFFFF80) != 0 && (_WORD)v5 != 0 )
            {
              LOWORD(v5) = v5 - 1;
              v16 >>= 1;
            }
            if ( v16 < 127 )
            {
LABEL_85:
              LOBYTE(v15) = 0;
              v17 = (unsigned __int16)v5;
              HIBYTE(v15) = v16;
LABEL_91:
              result = v15 | (v17 << 16);
              goto LABEL_92;
            }
          }
          else
          {
            v16 *= 4;
            if ( v16 <= 127 )
              goto LABEL_85;
          }
          LOBYTE(v16) = 127;
          goto LABEL_85;
        case 0x73u:
        case 0x7Du:
        case 0x8Cu:
        case 0x91u:
          result <<= 14;
          goto LABEL_92;
        case 0x75u:
        case 0x76u:
        case 0x85u:
        case 0x86u:
        case 0x95u:
        case 0x96u:
        case 0xA5u:
LABEL_87:
          v7 = (2 * v18 * result) >> 9;
          goto LABEL_88;
        case 0x77u:
          goto LABEL_74;
        case 0x83u:
        case 0x94u:
        case 0xA4u:
        case 0xAAu:
        case 0xABu:
        case 0xACu:
        case 0xADu:
        case 0xAEu:
        case 0xAFu:
        case 0xB2u:
        case 0xB3u:
        case 0xB4u:
        case 0xB5u:
        case 0xB6u:
        case 0xB7u:
        case 0xB8u:
        case 0xB9u:
        case 0xBAu:
        case 0xBBu:
          break;
        case 0xBCu:
          goto LABEL_61;
        default:
          goto LABEL_92;
      }
    }
  }
  else
  {
    if ( a1 == 66 )
      goto LABEL_19;
    if ( a1 <= 0x25u )
    {
      if ( a1 == 37 )
        goto LABEL_19;
      if ( a1 == 9 )
      {
LABEL_74:
        result = (4 * ((v3 * (unsigned int)(unsigned __int16)result) >> 7)) << (24 - v5);
        goto LABEL_92;
      }
      if ( a1 != 11 )
      {
        if ( a1 != 26 )
        {
          if ( a1 <= 0x1Au )
            goto LABEL_39;
          v6 = a1 <= 0x24u;
          goto LABEL_18;
        }
LABEL_25:
        v7 = ((v18 * result) >> 8) & 0xFFFFFFFE;
LABEL_88:
        result = -v7;
        goto LABEL_92;
      }
LABEL_61:
      if ( (_WORD)result == 512 )
        v15 = 0x7FFF;
      else
        v15 = (_WORD)result << 6;
      v17 = (unsigned __int16)(0x7FFF - v15);
      goto LABEL_91;
    }
    if ( a1 == 40 )
      goto LABEL_25;
    if ( a1 != 52 )
    {
      if ( a1 != 55 )
        goto LABEL_39;
      goto LABEL_25;
    }
  }
LABEL_19:
  if ( result == 512 )
    result = 0x7FFF;
  else
LABEL_21:
    result <<= 6;
LABEL_92:
  *a3 = result;
  return result;
}

