import inicio from '../styles/PagInicio.module.css';
import { useNavigate } from 'react-router-dom';

function PagInicio() {
    const navigate = useNavigate();

    const PathHome = () => {
        navigate('/app/home'); 
    };

    return (
        <div className={inicio.page}>
            <div className={inicio.content}>
                <div className={inicio['content-page']}>
                    <h1 className={inicio['text-3xl']}>Seja bem-vindo ao GIRA IOT</h1>
                    <button className={inicio['button-start']} onClick={PathHome}>
                        Clique aqui
                    </button>
                </div>
            </div>
        </div>
    );
}

export default PagInicio;
