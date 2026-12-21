// sub_1632B @ 0x1632b size 0x2ac
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_1632B(char a1)
{
  switch ( a1 )
  {
    case 0:
      if ( (_BYTE)dword_CB909 == 0 || (unsigned __int8)dword_CB909 > 0x12u )
      {
        off_57318[0] = nullsub_2;
        off_57324[0] = nullsub_4;
        return 0;
      }
      off_57318[0] = sub_216F4;
      off_57324[0] = (int (*)())sub_2B104;
      return 1;
    case 1:
      switch ( BYTE1(dword_CB909) )
      {
        case 1:
        case 2:
        case 3:
        case 7:
        case 8:
        case 0xC:
        case 0xE:
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
          off_5731C[0] = sub_21E4C;
          off_57328[0] = (int (*)())sub_2BC98;
          return 1;
        case 4:
        case 5:
        case 6:
        case 0xD:
          off_5731C[0] = sub_21AF4;
          off_57328[0] = (int (*)())sub_2B824;
          return 1;
        default:
          off_5731C[0] = nullsub_2;
          off_57328[0] = nullsub_4;
          return 0;
      }
    case 2:
      switch ( byte_CB908 )
      {
        case 0:
          switch ( BYTE2(dword_CB909) )
          {
            case 1:
              off_57320 = sub_23944;
              off_5732C = (int (*)())sub_2E650;
              return 1;
            case 2:
            case 3:
            case 4:
            case 8:
            case 9:
            case 0x14:
            case 0x16:
              off_57320 = sub_2367C;
              off_5732C = (int (*)())sub_2E260;
              return 1;
            case 5:
            case 6:
            case 7:
            case 0x15:
              off_57320 = sub_23308;
              off_5732C = (int (*)())sub_2DDD4;
              return 1;
            case 0xA:
              off_57320 = sub_22E80;
              off_5732C = (int (*)())sub_2D684;
              return 1;
            case 0xB:
              off_57320 = sub_22994;
              off_5732C = (int (*)())sub_2CF40;
              return 1;
            case 0xC:
            case 0xD:
              off_57320 = sub_22518;
              off_5732C = (int (*)())sub_2C7FC;
              return 1;
            case 0xE:
            case 0xF:
            case 0x10:
            case 0x11:
              off_57320 = sub_2225C;
              off_5732C = (int (*)())sub_2C2E0;
              return 1;
            case 0x13:
              off_57320 = sub_220F8;
              off_5732C = (int (*)())sub_2C070;
              return 1;
            default:
              goto LABEL_12;
          }
        case 1:
          if ( BYTE2(dword_CB909) == 0 || BYTE2(dword_CB909) > 2u )
            goto LABEL_12;
          off_57320 = sub_23F90;
          off_5732C = (int (*)())sub_23A94;
          return 1;
        case 2:
          if ( BYTE2(dword_CB909) == 0 )
            goto LABEL_12;
          if ( BYTE2(dword_CB909) <= 4u )
          {
            off_57320 = sub_24416;
            off_5732C = (int (*)())sub_23AC8;
          }
          else if ( BYTE2(dword_CB909) <= 7u )
          {
            off_57320 = sub_2442C;
            off_5732C = (int (*)())sub_2E72C;
          }
          else
          {
            if ( BYTE2(dword_CB909) != 8 )
              goto LABEL_12;
            off_57320 = sub_24798;
            off_5732C = (int (*)())sub_2EA1C;
          }
          return 1;
        case 3:
          if ( BYTE2(dword_CB909) == 0 )
          {
LABEL_12:
            off_57320 = nullsub_2;
            off_5732C = nullsub_4;
            return 0;
          }
          if ( BYTE2(dword_CB909) <= 8u )
            goto LABEL_15;
          if ( BYTE2(dword_CB909) != 9 )
          {
            if ( BYTE2(dword_CB909) > 0xCu )
              goto LABEL_12;
LABEL_15:
            off_57320 = sub_2499C;
            off_5732C = (int (*)())sub_2EC20;
            return 1;
          }
          off_57320 = sub_250B5;
          off_5732C = (int (*)())sub_23AFC;
          return 1;
        default:
          return 0;
      }
    default:
      return 0;
  }
}

