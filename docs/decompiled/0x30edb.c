// sub_30EDB @ 0x30edb size 0x1aa
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_30EDB(char a1, int a2)
{
  int v2; // ebx
  int v3; // edi
  int v4; // esi
  bool v5; // cc
  int v6; // esi

  if ( a1 == 1 || a1 == 2 || a1 == 3 )
  {
    switch ( a1 )
    {
      case 1:
        LOWORD(v2) = 0;
        LOWORD(v3) = 127;
        v4 = (int)&unk_4D0F0;
        break;
      case 2:
        LOWORD(v2) = 0;
        LOWORD(v3) = 127;
        v4 = (int)&unk_4D1F0;
        break;
      case 3:
        LOWORD(v2) = 0;
        LOWORD(v3) = 127;
        v4 = (int)&unk_4D2F0;
        break;
      default:
        v4 = a2 >> 16;
        LOWORD(v3) = HIWORD(a2);
        LOWORD(v2) = HIWORD(a2);
        break;
    }
    while ( (unsigned __int16)v3 - (unsigned __int16)v2 > 1 )
    {
      if ( *(__int16 *)(v4 + 2 * (((unsigned __int16)v2 + (unsigned __int16)v3) / 2)) <= SHIWORD(a2) )
        v3 = ((unsigned __int16)v2 + (unsigned __int16)v3) / 2;
      else
        v2 = ((unsigned __int16)v2 + (unsigned __int16)v3) / 2;
    }
    v5 = *(__int16 *)(v4 + 2 * (unsigned __int16)v2) - SHIWORD(a2) < SHIWORD(a2)
                                                                   - *(__int16 *)(v4 + 2 * (unsigned __int16)v3);
  }
  else
  {
    if ( a1 != 4 && a1 != 5 && a1 != 7 && a1 != 8 && a1 != 9 )
      return 0;
    switch ( a1 )
    {
      case 4:
        LOWORD(v2) = 0;
        LOWORD(v3) = 63;
        v6 = (int)&unk_4D3F0;
        break;
      case 5:
        LOWORD(v2) = 0;
        LOWORD(v3) = 500;
        v6 = (int)&unk_4D470;
        break;
      case 7:
        LOWORD(v2) = 0;
        LOWORD(v3) = 14;
        v6 = (int)&unk_4DA60;
        break;
      case 8:
        LOWORD(v2) = 1;
        LOWORD(v3) = 480;
        v6 = (int)&unk_4DA80;
        break;
      case 9:
        LOWORD(v2) = 0;
        LOWORD(v3) = 63;
        v6 = (int)&unk_4DE48;
        break;
      default:
        v6 = a2 >> 16;
        LOWORD(v3) = HIWORD(a2);
        LOWORD(v2) = HIWORD(a2);
        break;
    }
    while ( (unsigned __int16)v3 - (unsigned __int16)v2 > 1 )
    {
      if ( *(__int16 *)(v6 + 2 * (((unsigned __int16)v2 + (unsigned __int16)v3) / 2)) >= SHIWORD(a2) )
        v3 = ((unsigned __int16)v2 + (unsigned __int16)v3) / 2;
      else
        v2 = ((unsigned __int16)v2 + (unsigned __int16)v3) / 2;
    }
    v5 = SHIWORD(a2) - *(__int16 *)(v6 + 2 * (unsigned __int16)v2) < *(__int16 *)(v6 + 2 * (unsigned __int16)v3)
                                                                   - SHIWORD(a2);
  }
  if ( v5 )
    return v2;
  else
    return v3;
}

