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
    color: '#00A896',
  },
  housing: {
    icon: HouseLineIcon,
    label: 'Housing',
    color: '#F07167',
  },
  mobility: {
    icon: TrainIcon,
    label: 'Mobility',
    color: '#8367C7',
  },
  labourMarket: {
    icon: BriefcaseIcon,
    label: 'Labour Market',
    color: '#E9A23B',
  },
  cultureAndTourism: {
    icon: CameraIcon,
    label: 'Culture & Tourism',
    color: '#328CCB',
  },
};

export default categories;
