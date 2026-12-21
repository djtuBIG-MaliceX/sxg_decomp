// sub_1781B @ 0x1781b size 0x5b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1781B(int a1)
{
  int result; // eax

  switch ( a1 )
  {
    case 0:
      result = dword_573E0;
      break;
    case 1:
      result = dword_573E4;
      break;
    case 2:
      result = dword_573E8;
      break;
    case 3:
      result = dword_573EC;
      break;
    case 4:
      result = dword_573F0;
      break;
    case 5:
      result = dword_573F4;
      break;
    case 6:
      result = dword_573F8;
      break;
    case 7:
      result = dword_573FC;
      break;
    case 8:
      result = dword_57400;
      break;
    case 9:
      result = dword_57404;
      break;
    default:
      result = 0;
      break;
  }
  return result;
}

