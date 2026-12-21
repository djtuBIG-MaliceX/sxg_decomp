// sub_2076B @ 0x2076b size 0x9c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __usercall sub_2076B@<al>(unsigned int a1@<eax>, int a2@<ecx>)
{
  switch ( a2 )
  {
    case 9:
      LOBYTE(a1) = sub_20494(0xFFu, a1);
      break;
    case 10:
      LOBYTE(a1) = sub_20494(0, a1);
      break;
    case 11:
      LOBYTE(a1) = sub_20494(1u, a1);
      break;
    case 12:
      LOBYTE(a1) = sub_20494(2u, a1);
      break;
    case 14:
      LOBYTE(a1) = sub_1966D(0, COERCE_FLOAT(HIWORD(a1)), a1);
      break;
    case 15:
      LOBYTE(a1) = sub_1966D(1, COERCE_FLOAT(HIWORD(a1)), a1);
      break;
    case 16:
      LOBYTE(a1) = sub_1966D(2, COERCE_FLOAT(HIWORD(a1)), a1);
      break;
    case 17:
      LOBYTE(a1) = sub_1966D(3, COERCE_FLOAT(HIWORD(a1)), a1);
      break;
    case 18:
      LOBYTE(a1) = sub_1F2BB(a1, 1);
      break;
    case 19:
      LOBYTE(a1) = sub_1F2BB(a1, 0);
      break;
    case 20:
      LOBYTE(a1) = sub_282F6(HIWORD(a1), a1 & 0xFFFF03FF);
      break;
    case 21:
      LOBYTE(a1) = sub_28320(HIWORD(a1), a1);
      break;
    case 25:
      LOBYTE(a1) = sub_2053E(255, a1);
      break;
    case 26:
      LOBYTE(a1) = sub_2053E(0, a1);
      break;
    case 27:
      LOBYTE(a1) = sub_2053E(1, a1);
      break;
    case 28:
      LOBYTE(a1) = sub_2053E(2, a1);
      break;
    default:
      return a1;
  }
  return a1;
}

