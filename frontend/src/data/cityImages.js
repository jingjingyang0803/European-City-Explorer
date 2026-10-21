const cityImages = {
  Tirana: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Tirana_Panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Tirana_Panorama.jpg',
  },
  Vienna: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Vienna_panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Vienna_panorama.jpg',
  },
  Minsk: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/View_of_Minsk.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:View_of_Minsk.jpg',
  },
  Brussels: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Bruxelles_-_Grand-Place.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Bruxelles_-_Grand-Place.jpg',
  },
  Sarajevo: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Sarajevo_B_panorama.JPG?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Sarajevo_B_panorama.JPG',
  },
  Sofia: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Panorama_of_Sofia.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Panorama_of_Sofia.jpg',
  },
  Zagreb: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Zagreb_panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Zagreb_panorama.jpg',
  },
  Nicosia: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Nicosia_old_town_walled_historic_city_Nicosia_Republic_of_Cyprus.jpg?width=640',
    attributionUrl:
      'https://commons.wikimedia.org/wiki/File:Nicosia_old_town_walled_historic_city_Nicosia_Republic_of_Cyprus.jpg',
  },
  Prague: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Panorama_of_Prague.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Panorama_of_Prague.jpg',
  },
  Copenhagen: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Nyhavn-panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Nyhavn-panorama.jpg',
  },
  Tallinn: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Tallinn_Panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Tallinn_Panorama.jpg',
  },
  Helsinki: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Helsinki_Cathedral.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Helsinki_Cathedral.jpg',
  },
  Paris: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Paris_skyline.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Paris_skyline.jpg',
  },
  Berlin: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Berlin_Skyline.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Berlin_Skyline.jpg',
  },
  Athens: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Athens_Panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Athens_Panorama.jpg',
  },
  Budapest: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Budapest_panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Budapest_panorama.jpg',
  },
  Reykjavik: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Reykjavik_Panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Reykjavik_Panorama.jpg',
  },
  Dublin: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Ha%27Penny_Bridge_in_Dublin%2C_Ireland.jpg?width=640',
    attributionUrl:
      'https://commons.wikimedia.org/wiki/File:Ha%27Penny_Bridge_in_Dublin%2C_Ireland.jpg',
  },
  Rome: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Rome_panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Rome_panorama.jpg',
  },
  Pristina: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Panorama_of_Prishtina.JPG?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Panorama_of_Prishtina.JPG',
  },
  Riga: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Riga_Panorama.JPG?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Riga_Panorama.JPG',
  },
  Vaduz: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Vaduz_Castle.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Vaduz_Castle.jpg',
  },
  Vilnius: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Vilniaus_panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Vilniaus_panorama.jpg',
  },
  Luxembourg: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Luxemburg_City_panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Luxemburg_City_panorama.jpg',
  },
  Valletta: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Panorama_of_Valletta.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Panorama_of_Valletta.jpg',
  },
  Chisinau: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Chisinau_Center.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Chisinau_Center.jpg',
  },
  Monaco: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/View_of_Monaco_and_harbor.JPG?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:View_of_Monaco_and_harbor.JPG',
  },
  Podgorica: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Podgorica_panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Podgorica_panorama.jpg',
  },
  Amsterdam: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Amsterdam_panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Amsterdam_panorama.jpg',
  },
  Skopje: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Skopje_panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Skopje_panorama.jpg',
  },
  Oslo: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Oslo_City_Panorama.JPG?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Oslo_City_Panorama.JPG',
  },
  Warsaw: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Skyline_of_Warsaw.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Skyline_of_Warsaw.jpg',
  },
  Lisbon: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Lisboa-lisbon-_panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Lisboa-lisbon-_panorama.jpg',
  },
  Bucharest: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Bucharest-Skyline-01.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Bucharest-Skyline-01.jpg',
  },
  Belgrade: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Belgrade_Panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Belgrade_Panorama.jpg',
  },
  Bratislava: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Bratislava_-_panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Bratislava_-_panorama.jpg',
  },
  Ljubljana: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Ljubljana_panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Ljubljana_panorama.jpg',
  },
  Madrid: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Madrid_Panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Madrid_Panorama.jpg',
  },
  Stockholm: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Stockholm_panorama.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Stockholm_panorama.jpg',
  },
  Bern: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Bern_Panorama_01.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:Bern_Panorama_01.jpg',
  },
  Kyiv: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/Panorama_of_Kyiv_from_Saint_Sophia_Monastery_5.jpg?width=640',
    attributionUrl:
      'https://commons.wikimedia.org/wiki/File:Panorama_of_Kyiv_from_Saint_Sophia_Monastery_5.jpg',
  },
  London: {
    src: 'https://commons.wikimedia.org/wiki/Special:Redirect/file/London_Skyline.jpg?width=640',
    attributionUrl: 'https://commons.wikimedia.org/wiki/File:London_Skyline.jpg',
  },
};

export default cityImages;
