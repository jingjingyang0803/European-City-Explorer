import countries from 'i18n-iso-countries';

export default function CountryFlag({ countryCode, width = 20 }) {
  const flagCode = countries.alpha3ToAlpha2(countryCode)?.toLowerCase();

  if (!flagCode) return null;

  return (
    <span
      className={`fi fi-${flagCode}`}
      role="img"
      aria-label={`${countryCode} flag`}
      style={{
        display: 'inline-block',
        width,
        height: width * 0.75,
        flexShrink: 0,
      }}
    />
  );
}
