import { useNavigate } from 'react-router-dom';
import buttonHome from '../styles/Home.module.css';
import sensor from '../assets/sensor.png';
import ambiente from '../assets/map.png';
import controle from '../assets/admin-panel.png';

export function Home() {
    const navigate = useNavigate();

    return (
        <div className={buttonHome.home}>
            <div className={buttonHome.home_container}>
                <div className={buttonHome.content_buttons}>
                    <button
                        className={buttonHome.temp_button}
                        onClick={() => navigate('/app/sensores')}
                    ><div className={buttonHome.content_container}>
                            <img src={sensor} alt="Ícone do sensor" className={buttonHome.icon} />
                            Sensores
                        </div>

                    </button>

                    <button
                        className={buttonHome.id_button}
                        onClick={() => navigate('/app/ambiente')}
                    ><div className={buttonHome.content_container}>
                            <img src={ambiente} alt="Ícone do sensor" className={buttonHome.icon} />
                            Ambiente
                        </div>
                    </button>

                    <button
                        className={buttonHome.identify_people}
                        onClick={() => navigate('/app/controle-acesso')}
                    ><div className={buttonHome.content_container}>
                            <img src={controle} alt="Ícone do sensor" className={buttonHome.icon} />
                            Controle de acesso
                        </div>
                    </button>
                </div>
            </div>
        </div>
    );
}

export default Home;
