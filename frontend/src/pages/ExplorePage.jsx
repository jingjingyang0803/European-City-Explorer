import Map from '../components/map/Map';

export default function ExplorePage({ appliedPreferences }) {
  return (
    <section className="explore-map">
      <Map appliedPreferences={appliedPreferences} />
    </section>
  );
}
