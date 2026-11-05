import {
  BriefcaseIcon,
  CameraIcon,
  HeartbeatIcon,
  HouseLineIcon,
  TrainIcon,
} from '@phosphor-icons/react';

export const categories = {
  qualityOfLife: {
    apiKey: 'quality_of_life',
    icon: HeartbeatIcon,
    label: 'Quality of Life',
    color: '#00A896',
  },
  housing: {
    apiKey: 'housing',
    icon: HouseLineIcon,
    label: 'Housing',
    color: '#F07167',
  },
  mobility: {
    apiKey: 'mobility',
    icon: TrainIcon,
    label: 'Mobility',
    color: '#8367C7',
  },
  labourMarket: {
    apiKey: 'labour_market',
    icon: BriefcaseIcon,
    label: 'Labour Market',
    color: '#E9A23B',
  },
  cultureAndTourism: {
    apiKey: 'culture_education_and_tourism',
    icon: CameraIcon,
    label: 'Culture & Tourism',
    color: '#328CCB',
  },
};

export default categories;
