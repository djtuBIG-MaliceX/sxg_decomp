// sub_282AF @ 0x282af size 0x41
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
BOOLEAN __stdcall sub_282AF(PLARGE_INTEGER Time, CSHORT a2, CSHORT a3, CSHORT a4)
{
  struct _TIME_FIELDS TimeFields; // [esp+0h] [ebp-10h] BYREF

  TimeFields.Year = a2;
  TimeFields.Month = a3;
  TimeFields.Day = a4;
  TimeFields.Milliseconds = 0;
  TimeFields.Second = 0;
  TimeFields.Minute = 0;
  TimeFields.Hour = 0;
  return RtlTimeFieldsToTime(&TimeFields, Time);
}

