// sub_30591 @ 0x30591 size 0xc4
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_30591(unsigned int a1, int a2)
{
  int v2; // esi
  unsigned __int64 v3; // rax
  unsigned __int64 v4; // rax
  int v6; // [esp+Ch] [ebp+8h]

  v2 = 0;
  switch ( a1 )
  {
    case 0u:
      v3 = __rdtsc();
      v6 = v3;
      sub_30504();
      v4 = __rdtsc();
      return v4 - v6;
    case 5u:
      word_EB4B0 = 0;
      word_EB4B4 = 0;
      word_EB4B8 = 0;
      return v2;
    case 0x14u:
      sub_31AD9(a2);
      return v2;
    case 0x20u:
      sub_3366B();
      sub_30AF2();
      return v2;
    case 0x30u:
      word_E8CAC = a2;
      return v2;
    case 0x40u:
      sub_32BC0();
      return v2;
    case 0x50u:
      sub_31826();
      return v2;
    case 0x51u:
      nullsub_8();
      return v2;
    case 0x60u:
      return sub_30374(a2);
    case 0x61u:
      return sub_303BB(a2);
    default:
      return 2;
  }
}

