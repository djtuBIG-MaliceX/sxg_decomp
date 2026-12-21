// sub_193A4 @ 0x193a4 size 0x264
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_193A4(int a1, float a2)
{
  char result; // al

  if ( LOBYTE(a2) >= 0xFCu )
  {
    if ( LOBYTE(a2) >= 0xFEu )
      sub_2834B(a1);
    sub_1E980(a1);
    if ( (LOBYTE(a2) & 1) != 0 )
      sub_1E631(a1);
    if ( (_BYTE)a1 == 2 && word_CBB82 == 1 )
      LOWORD(dword_CBB62) = 127;
    LOBYTE(a2) = -1;
  }
  if ( (_BYTE)a1 != 0 )
  {
    if ( (unsigned __int8)a1 == 1 )
    {
      result = byte_19659[BYTE1(dword_CB909) - 1];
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
          result = sub_1A2FD(LODWORD(a2));
          break;
        case 7:
        case 8:
        case 0xE:
        case 0x14:
          result = sub_1A59A(LODWORD(a2));
          break;
        case 9:
        case 0xA:
        case 0xB:
          return result;
        default:
          result = BYTE1(dword_CB909) - 1;
          break;
      }
    }
    else if ( (unsigned __int8)a1 == 2 )
    {
      if ( byte_CB908 != 0 )
      {
        if ( byte_CB908 == 1 )
        {
          if ( BYTE2(dword_CB909) == 1 )
          {
            return sub_1C8BD(SLOBYTE(a2));
          }
          else
          {
            result = BYTE2(dword_CB909) - 2;
            if ( BYTE2(dword_CB909) == 2 )
              return sub_1CC4A(SLOBYTE(a2));
          }
        }
        else if ( byte_CB908 == 2 )
        {
          result = BYTE2(dword_CB909);
          if ( BYTE2(dword_CB909) != 0 )
          {
            if ( BYTE2(dword_CB909) <= 4u )
            {
              return sub_1D288(SLOBYTE(a2));
            }
            else if ( BYTE2(dword_CB909) <= 6u )
            {
              return sub_1D689(LODWORD(a2));
            }
            else if ( BYTE2(dword_CB909) == 7 )
            {
              return sub_1D85F(a2);
            }
            else if ( BYTE2(dword_CB909) == 8 )
            {
              return sub_1CF3D(SLOBYTE(a2));
            }
          }
        }
        else
        {
          result = byte_CB908 - 3;
          if ( byte_CB908 == 3 )
          {
            result = BYTE2(dword_CB909);
            if ( BYTE2(dword_CB909) != 0 )
            {
              if ( BYTE2(dword_CB909) <= 8u )
              {
                return sub_1DA8B(SLOBYTE(a2));
              }
              else if ( BYTE2(dword_CB909) == 9 )
              {
                return sub_1DDF1(LODWORD(a2));
              }
              else if ( BYTE2(dword_CB909) <= 0xCu )
              {
                return sub_1E07C(SLOBYTE(a2));
              }
            }
          }
        }
      }
      else
      {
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
            result = sub_1A801(a2);
            break;
          case 8:
          case 9:
          case 0x16:
            result = sub_1AB44(a2);
            break;
          case 0xA:
            result = sub_1BE48(LODWORD(a2));
            break;
          case 0xB:
            result = sub_1C104(a2);
            break;
          case 0xC:
            result = sub_1C372(a2);
            break;
          case 0xD:
            result = sub_1C5F7(LODWORD(a2));
            break;
          case 0xE:
            result = sub_1AE55(LODWORD(a2));
            break;
          case 0xF:
            result = sub_1B0F9(LODWORD(a2));
            break;
          case 0x10:
            result = sub_1B394(LODWORD(a2));
            break;
          case 0x11:
            result = sub_1B666(LODWORD(a2));
            break;
          case 0x12:
            result = sub_1B9A0(LODWORD(a2));
            break;
          case 0x13:
            result = sub_1BB73(SLOBYTE(a2));
            break;
          default:
            result = BYTE2(dword_CB909) - 2;
            break;
        }
      }
    }
    else
    {
      return sub_1E1FD(LODWORD(a2));
    }
  }
  else
  {
    result = dword_CB909;
    if ( (_BYTE)dword_CB909 != 0 )
    {
      if ( (unsigned __int8)dword_CB909 <= 8u )
        return sub_19723(SLOBYTE(a2));
      if ( (unsigned __int8)dword_CB909 <= 0xAu || (_BYTE)dword_CB909 == 12 )
        return sub_19A39(SLOBYTE(a2));
      if ( (unsigned __int8)dword_CB909 > 0xCu && (unsigned __int8)dword_CB909 <= 0x12u )
        return sub_19723(SLOBYTE(a2));
    }
  }
  return result;
}

