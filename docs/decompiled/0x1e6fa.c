// sub_1E6FA @ 0x1e6fa size 0x201
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
BOOL __stdcall sub_1E6FA(char a1, const wchar_t *a2, unsigned __int16 a3)
{
  const wchar_t *v3; // eax
  unsigned __int16 *v5; // eax

  if ( (unsigned __int8)a2 >= 0x10u )
    return true;
  switch ( a1 )
  {
    case 0:
      if ( (_BYTE)dword_CB909 == 0 )
        return true;
      if ( (unsigned __int8)dword_CB909 > 8u )
      {
        if ( (unsigned __int8)dword_CB909 <= 0xCu )
        {
          v3 = (const wchar_t *)&unk_49330;
          break;
        }
        if ( (unsigned __int8)dword_CB909 > 0x12u )
          return true;
      }
      v3 = (const wchar_t *)&unk_492F0;
      break;
    case 1:
      switch ( BYTE1(dword_CB909) )
      {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 0xC:
        case 0xD:
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
          v3 = (const wchar_t *)&unk_49370;
          goto LABEL_51;
        case 7:
        case 8:
        case 0xE:
          v3 = (const wchar_t *)&unk_493B0;
          goto LABEL_51;
        default:
          return true;
      }
    case 2:
      switch ( byte_CB908 )
      {
        case 0:
          switch ( BYTE2(dword_CB909) )
          {
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 0x14:
            case 0x15:
              v3 = (const wchar_t *)&unk_494B0;
              goto LABEL_51;
            case 8:
            case 9:
            case 0x16:
              v3 = (const wchar_t *)&unk_494F0;
              goto LABEL_51;
            case 0xA:
              v3 = (const wchar_t *)&unk_49530;
              goto LABEL_51;
            case 0xB:
              v3 = (const wchar_t *)&unk_49570;
              goto LABEL_51;
            case 0xC:
              v3 = (const wchar_t *)&unk_495B0;
              goto LABEL_51;
            case 0xD:
              v3 = (const wchar_t *)&unk_495F0;
              goto LABEL_51;
            case 0xE:
              v3 = (const wchar_t *)&unk_49630;
              goto LABEL_51;
            case 0xF:
              v3 = (const wchar_t *)&unk_49670;
              goto LABEL_51;
            case 0x10:
              v3 = (const wchar_t *)&unk_496B0;
              goto LABEL_51;
            case 0x11:
              v3 = (const wchar_t *)&unk_496F0;
              goto LABEL_51;
            case 0x13:
              v3 = a4l;
              goto LABEL_51;
            default:
              return true;
          }
        case 1:
          if ( BYTE2(dword_CB909) == 1 )
          {
            v3 = (const wchar_t *)&unk_49830;
          }
          else
          {
            if ( BYTE2(dword_CB909) != 2 )
              return true;
            v3 = (const wchar_t *)&unk_49870;
          }
          break;
        case 2:
          switch ( BYTE2(dword_CB909) )
          {
            case 1:
            case 2:
              v3 = (const wchar_t *)&off_498B0;
              goto LABEL_51;
            case 3:
            case 4:
              v3 = (const wchar_t *)&unk_498F0;
              goto LABEL_51;
            case 5:
            case 6:
              v3 = (const wchar_t *)&unk_49930;
              goto LABEL_51;
            case 7:
              v3 = (const wchar_t *)&unk_49970;
              goto LABEL_51;
            case 8:
              v3 = (const wchar_t *)&unk_499B0;
              goto LABEL_51;
            default:
              return true;
          }
        case 3:
          if ( BYTE2(dword_CB909) == 0 )
            return true;
          if ( BYTE2(dword_CB909) <= 8u )
          {
            v3 = (const wchar_t *)&unk_499F0;
          }
          else if ( BYTE2(dword_CB909) == 9 )
          {
            v3 = (const wchar_t *)&unk_49A30;
          }
          else
          {
            if ( BYTE2(dword_CB909) > 0xCu )
              return true;
            v3 = (const wchar_t *)&unk_49A70;
          }
          break;
        default:
          v3 = a2;
          break;
      }
      break;
    case 3:
      v3 = (const wchar_t *)&unk_49AB0;
      break;
    default:
      return true;
  }
LABEL_51:
  v5 = (unsigned __int16 *)&v3[2 * (unsigned __int8)a2];
  return *v5 == 0 && v5[1] == 0 || a3 < *v5 || a3 > v5[1];
}

