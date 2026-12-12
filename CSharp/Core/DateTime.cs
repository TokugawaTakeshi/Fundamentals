namespace Fundamentals;

public static class DateTime
{
  
  public const byte DAYS_COUNT_IN_WEEK = 7;
  public const byte MAXIMAL_DAYS_IN_MONTH = 31;

  public const byte MONTHS_COUNT_IN_YEAR = 12;
  
  public const byte HOURS_COUNT_IN_STELLAR_DAY = 24;
  public const byte NOON_HOUR_NUMBER_IN_24_HOUR_FORMAT = 12;

  public const byte MINUTES_COUNT_IN_HOUR = 60;
  
  public const byte SECONDS_COUNT_IN_MINUTE = 60;

  public sealed class DaysOfWeekNames
  {
    
    public static readonly DaysOfWeekNames sunday = new(nameof(sunday), "SUNDAY");
    public static readonly DaysOfWeekNames monday = new(nameof(monday), "MONDAY");
    public static readonly DaysOfWeekNames tuesday = new(nameof(monday), "TUESDAY");
    public static readonly DaysOfWeekNames wednesday = new(nameof(monday), "WEDNESDAY");
    public static readonly DaysOfWeekNames thursday = new(nameof(monday), "THURSDAY");
    public static readonly DaysOfWeekNames friday = new(nameof(monday), "FRIDAY");
    public static readonly DaysOfWeekNames saturday = new(nameof(monday), "SATURDAY");
    
    public string Key { get; }
    public string Value { get; }
    
    /* [ Approach ] Forbid outside instances. */
    private DaysOfWeekNames(string key, string value) { Key = key; Value = value; }
    
    public override string ToString() => Value;
    
    /* [ Approach ] Passes to string APIs; no conversion back from string. */
    public static implicit operator string(DaysOfWeekNames d) => d.Value;

    // public static bool TryParse(string? value, [NotNullWhen(true)] out DaysOfWeekNames? result) { … }
    
    /* [ Performance Optimization ] Lazy Building */
    private static class Cache
    {
      internal static readonly DaysOfWeekNames[] All = [
        sunday, 
        monday,
        tuesday,
        wednesday,
        thursday,
        friday,
        saturday
      ];
    }
    
  } 
  
  public static class MonthsNames {
    public const string january = "JANUARY";
    public const string february = "FEBRUARY";
    public const string march = "MARCH";
    public const string april = "APRIL";
    public const string may = "MAY";
    public const string june = "JUNE";
    public const string july = "JULY";
    public const string august = "AUGUST";
    public const string september = "SEPTEMBER";
    public const string october = "OCTOBER";
    public const string november = "NOVEMBER";
    public const string december = "DECEMBER";
  }
  
  public const byte CHARACTERS_COUNT_IN_FULL_ISO8601_STRING = 24;
  public const byte  MAXIMAL_CHARACTERS_COUNT_IN_DATE_PART_OF_ISO8601_STRING = 10;
  
}