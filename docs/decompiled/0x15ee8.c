// sub_15EE8 @ 0x15ee8 size 0x21f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_15EE8(int a1, _BYTE *a2, int a3)
{
  int result; // eax
  _BYTE *v4; // ecx
  int v5; // edx
  int v6; // eax
  _DWORD *v7; // esi

  result = 0;
  switch ( a1 )
  {
    case 0:
      result = sub_17F8C();
      break;
    case 1:
      result = sub_17F84(a2, a3);
      break;
    case 2:
      result = sub_18188(&dword_57390);
      break;
    case 3:
      result = sub_17FB4(&dword_57390);
      break;
    case 4:
      result = sub_1826A(dword_57390, a2, a3);
      break;
    case 5:
      result = sub_184BD(dword_57390, a2);
      break;
    case 6:
      result = sub_179BC(a2);
      break;
    case 7:
      result = sub_17F57(dword_57390, a2, a3);
      break;
    case 8:
    case 15:
      result = sub_15911();
      break;
    case 9:
      result = sub_179EC();
      break;
    case 10:
      result = sub_179FD();
      break;
    case 11:
      v4 = a2;
      v5 = dword_57390;
      if ( dword_57390 != 0 )
      {
        *(_DWORD *)((char *)word_10028 + dword_57390) = a2;
        v6 = a3;
        for ( *(_DWORD *)(v5 + 65580) = a3; v6 != 0; --v6 )
          *v4++ ^= 0x5Cu;
        goto LABEL_38;
      }
      result = 5;
      break;
    case 12:
      result = sub_16DE4(dword_57390, a2, a3);
      break;
    case 13:
      result = sub_1679E(dword_57390, a2);
      break;
    case 14:
      result = sub_208AF(a2, a3);
      break;
    case 16:
      result = sub_173A0(dword_57390, a2);
      break;
    case 17:
      result = sub_30591(a2, a3);
      break;
    case 18:
      result = sub_17987(dword_57390, a2, a3);
      break;
    case 19:
      result = sub_1854D(dword_57390, a2, a3);
      break;
    case 20:
      result = sub_17E79(dword_57390, a3);
      break;
    case 21:
      result = sub_2FB77(a2, a3);
      break;
    case 22:
      result = sub_173A5(1);
      break;
    case 23:
      result = sub_173A5(0);
      break;
    case 26:
      result = sub_3028A(a2, a3);
      break;
    case 27:
      result = sub_2FBA1(a2);
      break;
    case 28:
      result = sub_2FBA6();
      break;
    case 29:
      result = sub_2FB57(a2);
      break;
    case 30:
      result = sub_15E2A(a3, dword_57390, a2);
      break;
    case 31:
      v7 = (_DWORD *)((char *)word_10028 + dword_57390);
      if ( *(_DWORD *)((char *)word_10028 + dword_57390) != 0 )
      {
        sub_27F17(*(_DWORD *)((char *)word_10028 + dword_57390));
        *v7 = 0;
      }
LABEL_38:
      result = 0;
      break;
    case 33:
      result = sub_18503(dword_57390, a2);
      break;
    default:
      return result;
  }
  return result;
}

