// sub_1854D @ 0x1854d size 0x7c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1854D(int a1, int a2, int a3)
{
  unsigned int v4; // ecx
  int v5; // ebx
  unsigned int v6; // eax

  if ( a1 == 0 )
    return 5;
  v4 = 44100;
  switch ( a2 )
  {
    case 0:
      v5 = 44100;
      break;
    case 1:
      v5 = 22050;
      break;
    case 2:
      v5 = 11025;
      break;
    case 3:
      v5 = 33075;
      break;
    default:
      return 8;
  }
  switch ( a3 )
  {
    case 0:
      v6 = 44100;
      break;
    case 1:
      v6 = 22050;
      v4 = 22050;
      break;
    case 2:
      v6 = 11025;
      v4 = 11025;
      break;
    case 3:
      v6 = 33075;
      break;
    default:
      return 8;
  }
  return sub_18488(v6, a1, v5, v4);
}

