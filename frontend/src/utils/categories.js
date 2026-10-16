import {
  BriefcaseIcon,
  CameraIcon,
  HeartbeatIcon,
  HouseLineIcon,
  TrainIcon,
} from '@phosphor-icons/react';

const categories = {
  qualityOfLife: {
    icon: HeartbeatIcon,
    label: 'Quality of Life',
    color: 'green',
  },
  housing: {
    icon: HouseLineIcon,
    label: 'Housing',
    color: 'red',
  },
  mobility: {
    icon: TrainIcon,
    label: 'Mobility',
    color: 'violet',
  },
  labourMarket: {
    icon: BriefcaseIcon,
    label: 'Labour Market',
    color: 'yellow',
  },
  cultureAndTourism: {
    icon: CameraIcon,
    label: 'Culture & Tourism',
    color: 'blue',
  },
};

export default categories;
