// sub_173B3 @ 0x173b3 size 0x312
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_173B3(int a1, int a2, int a3)
{
  int v3; // eax
  unsigned int v4; // eax

  if ( dword_573A0 == 0 )
  {
    if ( a3 != 0 )
    {
      switch ( a1 )
      {
        case 0:
          dword_573AC = sub_27CF1();
          dword_57458 = sub_27CB6();
          break;
        case 1:
          dword_573B4 = sub_27CF1();
          break;
        case 2:
          dword_573B8 = sub_27CF1();
          break;
        case 3:
          dword_573BC = sub_27CF1();
          dword_573C8 = 0;
          dword_573CC = 0;
          dword_573F0 = 0;
          dword_573F4 = 0;
          break;
        case 4:
          dword_573C0 = sub_27CF1();
          break;
        case 5:
          dword_573C4 = sub_27CF1();
          break;
        case 6:
          dword_573D0 = sub_27CF1();
          break;
        case 7:
          dword_573D4 = sub_27CF1();
          break;
        case 8:
          dword_573D8 = sub_27CF1();
          break;
        case 9:
          dword_573DC = a2;
          break;
        default:
          return;
      }
    }
    else
    {
      switch ( a1 )
      {
        case 0:
          v3 = sub_27CF1() - dword_573AC;
          dword_573B0 += v3 + dword_573DC;
          dword_573AC = v3;
          dword_573E0 = a2;
          dword_57408 = sub_27EB8(v3 - dword_573B4, a2, &unk_57430);
          v4 = sub_27CB6() - dword_57458;
          dword_57458 = v4;
          if ( v4 > dword_573A8 )
            dword_573A8 = v4;
          break;
        case 1:
          dword_573B4 = sub_27CF1() - dword_573B4;
          dword_573E4 = a2;
          dword_5740C = sub_27EB8(dword_573B4 - dword_573B8, a2, &unk_57434);
          break;
        case 2:
          dword_573B8 = sub_27CF1() - dword_573B8;
          dword_573E8 = a2;
          dword_57410 = sub_27EB8(dword_573B8 - dword_573BC, a2, &unk_57438);
          break;
        case 3:
          dword_573BC = sub_27CF1() - dword_573BC;
          dword_573EC = a2;
          dword_57414 = sub_27EB8(dword_573BC - dword_573CC, a2, &unk_5743C);
          dword_57418 = sub_27EB8(dword_573C8, dword_573F0, &unk_57440);
          dword_5741C = sub_27EB8(dword_573CC, dword_573F4, &unk_57444);
          break;
        case 4:
          dword_573C8 += sub_27CF1() - dword_573C0;
          dword_573F0 += a2;
          break;
        case 5:
          dword_573CC += sub_27CF1() - dword_573C4;
          dword_573F4 += a2;
          break;
        case 6:
          dword_573D0 = sub_27CF1() - dword_573D0;
          dword_573F8 = a2;
          dword_57420 = sub_27EB8(dword_573D0, a2, &unk_57448);
          break;
        case 7:
          dword_573D4 = sub_27CF1() - dword_573D4;
          dword_573FC = a2;
          dword_57424 = sub_27EB8(dword_573D4, a2, &unk_5744C);
          break;
        case 8:
          dword_573D8 = sub_27CF1() - dword_573D8;
          dword_57400 = a2;
          dword_57428 = sub_27EB8(dword_573D8, a2, &unk_57450);
          break;
        case 9:
          dword_57404 = a2;
          dword_5742C = sub_27EB8(dword_573DC, a2, &unk_57454);
          break;
        default:
          return;
      }
    }
  }
}

