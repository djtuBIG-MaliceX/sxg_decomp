// sub_2069C @ 0x2069c size 0xcf
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_2069C()
{
  if ( sub_2032A() != 0 )
    return -1;
  sub_27F76(1);
  *(_WORD *)((char *)&dword_CB909 + 3) = 24576;
  word_CB90E = 0x8000;
  byte_CBB90 = 1;
  byte_CBB93 = 0;
  sub_2834B(255);
  sub_1966D(3, COERCE_FLOAT(253), 0);
  sub_1F363(3);
  sub_1966D(0, COERCE_FLOAT(253), 1);
  sub_1F363(0);
  sub_1966D(1, COERCE_FLOAT(253), 0);
  sub_1F363(1);
  sub_1966D(2, COERCE_FLOAT(253), 0);
  sub_1F363(2);
  sub_1F2BB(0xFFu, 0);
  sub_27F76(0);
  dword_CBBA8 = 0;
  byte_CBBAC = sub_1632B(0);
  byte_CBBAD = sub_1632B(1);
  LOBYTE(dword_CBBAE) = sub_1632B(2);
  sub_2053E(255, 1);
  sub_20587();
  return 0;
}

