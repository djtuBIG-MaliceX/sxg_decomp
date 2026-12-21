// sub_1E980 @ 0x1e980 size 0x1ec
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1E980(int a1)
{
  unsigned __int8 *v1; // ecx
  int result; // eax
  int i; // edx
  unsigned __int16 v4; // si
  __int16 v5; // bx
  int v6; // edi
  const char *v7; // ecx
  int j; // edx
  __int16 v9; // di
  int v10; // esi
  __int16 v11; // [esp-4h] [ebp-10h]
  __int16 v12; // [esp-4h] [ebp-10h]
  const char *v13; // [esp+8h] [ebp-4h]

  if ( (_BYTE)a1 == 0 )
  {
    result = (int)&unk_49AF0 + 144 * (unsigned __int8)byte_4B28C[(unsigned __int8)dword_CB909];
    v1 = (unsigned __int8 *)&unk_4C9B0;
    v13 = (const char *)&unk_4C9E0;
    v11 = 45;
LABEL_17:
    LOWORD(i) = v11;
    v12 = 27;
    goto LABEL_18;
  }
  if ( (unsigned __int8)a1 == 1 )
  {
    v1 = (unsigned __int8 *)&unk_4C9FC;
    LOWORD(i) = 28;
    result = (int)&unk_49D30 + 76 * (unsigned __int8)byte_4B2A0[BYTE1(dword_CB909)];
    v13 = (const char *)&unk_4C9FC;
    v12 = 10;
LABEL_18:
    v4 = v12;
    goto LABEL_19;
  }
  if ( (unsigned __int8)a1 == 2 )
  {
    if ( byte_CB908 != 0 )
    {
      switch ( byte_CB908 )
      {
        case 1:
          result = (int)&unk_4A868 + 212 * (unsigned __int8)byte_4B2D0[BYTE2(dword_CB909)];
          break;
        case 2:
          result = (int)&unk_4AAE8 + 212 * (unsigned __int8)byte_4B2D4[BYTE2(dword_CB909)];
          break;
        case 3:
          result = (int)&unk_4AE38 + 212 * (unsigned __int8)byte_4B2E0[BYTE2(dword_CB909)];
          break;
        default:
          result = a1;
          break;
      }
    }
    else
    {
      result = (int)&unk_49F48 + 212 * (unsigned __int8)byte_4B2B8[BYTE2(dword_CB909)];
    }
    v1 = (unsigned __int8 *)&unk_4CA28;
    v13 = "$%&'()*+,-./0123456789:;<=>";
    v11 = 79;
    goto LABEL_17;
  }
  v1 = (unsigned __int8 *)&unk_4CA94;
  result = (int)&unk_4B25C;
  v13 = (const char *)&unk_4CA94;
  LOWORD(i) = 23;
  v4 = 0;
LABEL_19:
  for ( i = (unsigned __int16)i; i != 0; --i )
  {
    v5 = *(_WORD *)result;
    v6 = *v1;
    result += 2;
    ++v1;
    word_CB910[v6] = v5;
  }
  if ( v4 != 0 )
  {
    v7 = v13;
    for ( j = v4; j != 0; --j )
    {
      v9 = *(_WORD *)result;
      v10 = *(unsigned __int8 *)v7;
      result += 2;
      ++v7;
      word_CBA90[v10] = v9;
    }
  }
  if ( (_BYTE)a1 == 3 )
  {
    result = (unsigned __int8)byte_CBB90;
    if ( byte_CBB90 != 0 )
    {
      result = (unsigned __int8)byte_CBB90 - 1;
      if ( byte_CBB90 == 1 )
      {
        LOWORD(dword_CBA8A) = 496;
        LOWORD(dword_CB9C0) = 496;
        LOWORD(dword_CB928) = 496;
      }
      else
      {
        result = (unsigned __int8)byte_CBB90 - 2;
        if ( byte_CBB90 == 2 )
        {
          LOWORD(dword_CBA8A) = 480;
          LOWORD(dword_CB9C0) = 480;
          LOWORD(dword_CB928) = 480;
        }
        else
        {
          result = (unsigned __int8)byte_CBB90 - 3;
          if ( byte_CBB90 == 3 )
          {
            LOWORD(dword_CBA8A) = 500;
            LOWORD(dword_CB9C0) = 500;
            LOWORD(dword_CB928) = 500;
          }
        }
      }
    }
    else
    {
      LOWORD(dword_CBA8A) = 504;
      LOWORD(dword_CB9C0) = 504;
      LOWORD(dword_CB928) = 504;
    }
  }
  return result;
}

