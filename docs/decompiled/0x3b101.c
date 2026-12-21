// sub_3B101 @ 0x3b101 size 0x67
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3B101(char a1, unsigned __int8 a2, unsigned __int8 a3)
{
  char result; // al
  int v4; // edx
  _BYTE *v5; // ecx
  bool v6; // zf

  result = 0;
  switch ( a1 )
  {
    case 0:
      if ( a2 != 0 )
      {
        v4 = a2;
        v5 = (_BYTE *)dword_F34B0;
        goto LABEL_12;
      }
      break;
    case 'x':
      if ( a3 != 0 )
      {
        v4 = a3;
        v5 = (_BYTE *)dword_F3498;
        goto LABEL_12;
      }
      break;
    case 'y':
      v6 = *(_BYTE *)(a2 + dword_F34B4) == 0;
      goto LABEL_13;
    case '\x7F':
      if ( a3 != 0 )
      {
        v4 = a3;
        v5 = (_BYTE *)dword_F3490;
LABEL_12:
        v6 = v5[v4] == *v5;
LABEL_13:
        if ( v6 )
          return result;
      }
      break;
    default:
      return result;
  }
  return 1;
}

