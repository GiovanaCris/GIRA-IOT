import styles from '../styles/Header.module.css';
import logo from '../assets/react.svg';
// import { Link } from 'react-router-dom';

export function Header() {
    return (
        <header className={styles.container}>
            <div className={styles.content_header}>
                <img className={styles.logo} src={logo}/>
                {/* <nav className={styles.navegacao_header}>
                    <ul className={styles.lista}>
                        <li>
                            <Link to="home" className={styles.link}>HOME</Link>
                        </li>
                        <li>
                            <Link to="login" className={styles.link}>LOGIN</Link>
                        </li>
                        <li>
                            <Link to="sobre_nos" className={styles.link}>SOBRE NÓS</Link>
                        </li>
                    </ul>
                </nav> */}
            </div>
        </header>
    )
}