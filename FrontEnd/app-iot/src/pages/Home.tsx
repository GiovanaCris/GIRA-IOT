import { useNavigate } from 'react-router-dom';
import buttonHome from '../styles/Home.module.css';
import sensor from '../assets/sensor.png';
import ambiente from '../assets/map.png';
import controle from '../assets/admin-panel.png';
import banner from '../assets/BannerGira.png';
import circulos from '../assets/circulosAbout.png';

export function Home() {
    const navigate = useNavigate();

    return (
        <div className={buttonHome.home}>
            <img src={banner} alt='Banner incial' className={buttonHome.banner} />
            <h3 className={buttonHome.title_service}>UTILIZE NOSSOS SERVIÇOS</h3>
            <div className={buttonHome.home_container}>
                <div className={buttonHome.content_buttons}>
                    <button
                        className={buttonHome.temp_button}
                        onClick={() => navigate('/app/sensores')}
                    >
                        <div className={buttonHome.content_container}>
                            <img src={sensor} alt="Ícone do sensor" className={buttonHome.icon} />
                            Sensores
                        </div>
                    </button>

                    <button
                        className={buttonHome.id_button}
                        onClick={() => navigate('/app/ambiente')}
                    >
                        <div className={buttonHome.content_container}>
                            <img src={ambiente} alt="Ícone do ambiente" className={buttonHome.icon} />
                            Ambiente
                        </div>
                    </button>

                    <button
                        className={buttonHome.identify_people}
                        onClick={() => navigate('/app/controle-acesso')}
                    >
                        <div className={buttonHome.content_container}>
                            <img src={controle} alt="Ícone do controle de acesso" className={buttonHome.icon} />
                            Controle de acesso
                        </div>
                    </button>
                </div>

                <h2 className={buttonHome.titleAbout}>QUEM SOMOS?</h2>
                <section className={buttonHome.sobre}>
                    <div className={buttonHome.sobreLeft}>
                        <div className={buttonHome.sobreCircles}>
                            <img src={circulos} alt='Circulos de design' className={buttonHome.img_circle}></img>
                        </div>
                        <h2>
                            CONHEÇA UM POUCO <br /> SOBRE A TRACTIUM
                        </h2>
                    </div>

                    <div className={buttonHome.sobreRight}>
                        <p className={buttonHome.aboutText}>
                            Somos uma plataforma criada para o gerenciamento de sensores de temperatura,
                            luminosidade, contador e umidade. Buscamos agilizar o cotidiano dos usuários,
                            fornecendo também o histórico e o ambiente dos sensores. <br />
                            <a href="#" className={buttonHome.sobreLink}>
                                Clique aqui para saber mais
                            </a>
                        </p>
                    </div>
                </section>
            </div>
        </div>
    );
}

export default Home;
