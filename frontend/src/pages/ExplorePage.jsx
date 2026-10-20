import Map from '../components/map/CityMap';

export default function ExplorePage({ appliedPreferences }) {
  return (
    <section className="explore-map">
      <Map appliedPreferences={appliedPreferences} />
    </section>
  );
}
